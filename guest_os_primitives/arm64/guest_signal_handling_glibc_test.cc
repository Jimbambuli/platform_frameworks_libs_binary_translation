/*
 * Copyright (C) 2026 utzcoz
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "gtest/gtest.h"

#if defined(__GLIBC__)

#include <pthread.h>
#include <signal.h>
#include <unistd.h>

#include <cstdint>
#include <cstring>

#include "berberis/base/gettid.h"
#include "berberis/guest_os_primitives/guest_map_shadow.h"
#include "berberis/guest_os_primitives/guest_signal.h"
#include "berberis/guest_os_primitives/guest_thread.h"
#include "berberis/guest_os_primitives/guest_thread_manager.h"
#include "berberis/guest_os_primitives/scoped_pending_signals.h"
#include "berberis/guest_state/guest_addr.h"
#include "berberis/guest_state/guest_state.h"
#include "berberis/runtime/berberis.h"
#include "berberis/runtime/execute_guest.h"
#include "berberis/runtime_primitives/translation_cache.h"

#include "guest_signal_action.h"

namespace berberis {

namespace {

class ScopedExecutableCode {
 public:
  ScopedExecutableCode(const void* code, size_t size) : addr_(ToGuestAddr(code)), size_(size) {
    GuestMapShadow::GetInstance()->SetExecutable(addr_, size_);
  }
  ~ScopedExecutableCode() { GuestMapShadow::GetInstance()->ClearExecutable(addr_, size_); }

 private:
  GuestAddr addr_;
  size_t size_;
};

class ScopedGuestSignalAction {
 public:
  explicit ScopedGuestSignalAction(int sig) : sig_(sig) {
    int err = 0;
    SetGuestSignalHandler(sig_, nullptr, &saved_, &err);
  }
  ~ScopedGuestSignalAction() {
    int err = 0;
    SetGuestSignalHandler(sig_, &saved_, nullptr, &err);
  }

 private:
  int sig_;
  Guest_sigaction saved_{};
};

struct alignas(16) SignalCapture {
  int32_t sig = 0;
  int32_t info_signo = 0;
  uint64_t info_addr = 0;
  uint64_t ucontext_addr = 0;
  uint64_t handler_sp = 0;
};

static_assert(offsetof(SignalCapture, sig) == 0);
static_assert(offsetof(SignalCapture, info_signo) == 4);
static_assert(offsetof(SignalCapture, info_addr) == 8);
static_assert(offsetof(SignalCapture, ucontext_addr) == 16);
static_assert(offsetof(SignalCapture, handler_sp) == 24);

TEST(GuestSignalHandlingGlibcTest, DeliversSigusr1WithUcontextOnGuestStack) {
  pthread_t worker;
  ASSERT_EQ(0, pthread_create(
                   &worker,
                   nullptr,
                   [](void*) -> void* {
                     InitBerberis();
                     GuestThread* thread = GetCurrentGuestThread();
                     if (thread == nullptr) {
                       ADD_FAILURE() << "GetCurrentGuestThread returned nullptr";
                       return nullptr;
                     }

                     ScopedGuestSignalAction restore(SIGUSR1);

                     SignalCapture capture{};
                     uint64_t capture_addr = ToGuestAddr(&capture);

                     alignas(16) uint32_t handler_code[11] = {
                         0x58000129,  // ldr x9, .+36 (&capture)
                         0xb9000120,  // str w0, [x9, #0]
                         0xf9000521,  // str x1, [x9, #8]
                         0xb940002a,  // ldr w10, [x1, #0] (info->si_signo)
                         0xb900052a,  // str w10, [x9, #4]
                         0xf9000922,  // str x2, [x9, #16]
                         0x910003ea,  // mov x10, sp
                         0xf9000d2a,  // str x10, [x9, #24]
                         0xd65f03c0,  // ret
                         static_cast<uint32_t>(capture_addr & 0xffffffffULL),
                         static_cast<uint32_t>(capture_addr >> 32),
                     };
                     ScopedExecutableCode exec_handler(handler_code, sizeof(handler_code));

                     Guest_sigaction new_sa{};
                     new_sa.guest_sa_sigaction = ToGuestAddr(&handler_code[0]);
                     new_sa.sa_flags = SA_SIGINFO;
                     int err = 0;
                     EXPECT_TRUE(SetGuestSignalHandler(SIGUSR1, &new_sa, nullptr, &err));
                     EXPECT_EQ(err, 0);

                     // Guest caller invokes ARM64 __NR_tgkill (131), then continues past nop to stop_pc.
                     alignas(16) const uint32_t caller_code[] = {
                         0xd4000001,  // svc #0 (__NR_tgkill(x0=pid, x1=tid, x2=SIGUSR1))
                         0xd503201f,  // nop
                         0x14000001,  // b .+4
                     };
                     ScopedExecutableCode exec_caller(caller_code, sizeof(caller_code));

                     GuestAddr stack_base = 0;
                     size_t stack_size = 0;
                     size_t guard_size = 0;
                     thread->GetAttr(&stack_base, &stack_size, &guard_size);
                     GuestAddr pre_signal_sp = thread->GetStackTop();
                     EXPECT_NE(stack_base, 0u);
                     EXPECT_GT(pre_signal_sp, stack_base);

                     auto& cpu = thread->state()->cpu;
                     cpu.insn_addr = ToGuestAddr(&caller_code[0]);
                     cpu.sp = pre_signal_sp;
                     cpu.x[8] = 131;  // ARM64 __NR_tgkill
                     cpu.x[0] = static_cast<uint64_t>(getpid());
                     cpu.x[1] = static_cast<uint64_t>(GettidSyscall());
                     cpu.x[2] = static_cast<uint64_t>(SIGUSR1);

                     GuestAddr stop_pc = ToGuestAddr(&caller_code[0]) + sizeof(caller_code);
                     auto* cache = TranslationCache::GetInstance();
                     cache->SetStop(stop_pc);
                     ExecuteGuest(thread->state());
                     cache->TestingClearStop(stop_pc);

                     EXPECT_EQ(cpu.insn_addr, stop_pc);
                     EXPECT_EQ(capture.sig, SIGUSR1);
                     EXPECT_EQ(capture.info_signo, SIGUSR1);
                     EXPECT_NE(capture.info_addr, 0u);
                     EXPECT_NE(capture.ucontext_addr, 0u);
                     EXPECT_EQ(capture.ucontext_addr % 16, 0u);
                     EXPECT_LT(capture.ucontext_addr, pre_signal_sp);
                     EXPECT_GE(capture.ucontext_addr, stack_base);
                     EXPECT_LE(capture.handler_sp, capture.ucontext_addr);
                     return nullptr;
                   },
                   nullptr));
  ASSERT_EQ(0, pthread_join(worker, nullptr));
}

struct FaultCapture {
  uint64_t count = 0;
  uint64_t fault_address = 0;
  int32_t code = 0;
};

// Runs `insn` as guest code with a guest handler for `sig` that records the fault and steps over
// it.
void RunFaultingInsn(int sig, uint32_t insn, uint64_t address, FaultCapture* capture) {
  struct Args {
    int sig;
    uint32_t insn;
    uint64_t address;
    FaultCapture* capture;
  } args{sig, insn, address, capture};
  pthread_t worker;
  ASSERT_EQ(0,
            pthread_create(
                &worker,
                nullptr,
                [](void* p) -> void* {
                  auto* args = static_cast<Args*>(p);
                  InitBerberis();
                  GuestThread* thread = GetCurrentGuestThread();
                  ScopedGuestSignalAction restore(args->sig);
                  const uint64_t capture_addr = ToGuestAddr(args->capture);
                  alignas(16) uint32_t handler_code[] = {
                      0x58000189,  // ldr x9, .+48
                      0xf940012a,  // ldr x10, [x9]
                      0x9100054a,  // add x10, x10, #1
                      0xf900012a,  // str x10, [x9]
                      0xf940584a,  // ldr x10, [x2, #176]  // uc_mcontext.fault_address
                      0xf900052a,  // str x10, [x9, #8]
                      0xb940082a,  // ldr w10, [x1, #8]  // info->si_code
                      0xb900112a,  // str w10, [x9, #16]
                      0xf940dc4a,  // ldr x10, [x2, #440]  // uc_mcontext.pc
                      0x9100114a,  // add x10, x10, #4
                      0xf900dc4a,  // str x10, [x2, #440]
                      0xd65f03c0,  // ret
                      static_cast<uint32_t>(capture_addr & 0xffffffffULL),
                      static_cast<uint32_t>(capture_addr >> 32),
                  };
                  ScopedExecutableCode exec_handler(handler_code, sizeof(handler_code));
                  Guest_sigaction new_sa{};
                  new_sa.guest_sa_sigaction = ToGuestAddr(&handler_code[0]);
                  new_sa.sa_flags = SA_SIGINFO;
                  int err = 0;
                  EXPECT_TRUE(SetGuestSignalHandler(args->sig, &new_sa, nullptr, &err));

                  alignas(16) const uint32_t code[] = {args->insn, 0x14000001};  // b .+4
                  ScopedExecutableCode exec_code(code, sizeof(code));
                  auto& cpu = thread->state()->cpu;
                  cpu.insn_addr = ToGuestAddr(&code[0]);
                  cpu.sp = thread->GetStackTop();
                  cpu.x[1] = args->address;
                  cpu.x[3] = 0;
                  cpu.v[0] = 0x1234;
                  const GuestAddr stop_pc = ToGuestAddr(&code[0]) + sizeof(code);
                  auto* cache = TranslationCache::GetInstance();
                  cache->SetStop(stop_pc);
                  {
                    ScopedPendingSignalsEnabler enabler(thread);
                    ExecuteGuest(thread->state());
                  }
                  cache->TestingClearStop(stop_pc);
                  EXPECT_EQ(cpu.insn_addr, stop_pc);
                  EXPECT_TRUE(cpu.v[0] == 0x1234);  // a load that faults changes no register
                  return nullptr;
                },
                &args));
  ASSERT_EQ(0, pthread_join(worker, nullptr));
}

TEST(GuestSignalHandlingGlibcTest, MemoryFaultReachesHandlerWithAddress) {
  constexpr uint32_t kInsns[] = {
      0x3dc00020,  // ldr q0, [x1]
      0x3d800020,  // str q0, [x1]
      0xfd400020,  // ldr d0, [x1]
      0x3d400020,  // ldr b0, [x1]
      0x7d400020,  // ldr h0, [x1]
      0x3ce36820,  // ldr q0, [x1, x3]
      0xad400820,  // ldp q0, q2, [x1]
      0xad000820,  // stp q0, q2, [x1]
      0x4c407020,  // ld1 {v0.16b}, [x1]
      0x4c007020,  // st1 {v0.16b}, [x1]
      0xf9400024,  // ldr x4, [x1]
      0xf8240025,  // ldadd x4, x5, [x1]
      0xc8a47c25,  // cas x4, x5, [x1]
      0xb8248025,  // swp w4, w5, [x1]
      0xc85f7c24,  // ldxr x4, [x1]
  };
  for (uint32_t insn : kInsns) {
    FaultCapture capture;
    RunFaultingInsn(SIGSEGV, insn, 0x1230, &capture);
    EXPECT_EQ(capture.count, 1u) << std::hex << insn;
    EXPECT_EQ(capture.fault_address, 0x1230u) << std::hex << insn;
    EXPECT_EQ(capture.code, SEGV_MAPERR) << std::hex << insn;
  }
}

TEST(GuestSignalHandlingGlibcTest, UndefinedInsnHasKernelSiCode) {
  for (uint32_t insn :
       {0x00000007u /* udf #7 */, 0xd4400020u /* hlt #1 */, 0xd4000002u /* hvc #0 */}) {
    FaultCapture capture;
    RunFaultingInsn(SIGILL, insn, 0, &capture);
    EXPECT_EQ(capture.count, 1u) << std::hex << insn;
    EXPECT_EQ(capture.code, ILL_ILLOPC) << std::hex << insn;
  }
  FaultCapture capture;
  RunFaultingInsn(SIGTRAP, 0xd4200060 /* brk #3 */, 0, &capture);
  EXPECT_EQ(capture.count, 1u);
  EXPECT_EQ(capture.code, TRAP_BRKPT);
}

TEST(GuestSignalHandlingGlibcTest, SigactionRoundTripPreservesFlagsOnGlibc) {
  ScopedGuestSignalAction restore(SIGUSR2);

  alignas(16) const uint32_t dummy_handler[] = {
      0xd65f03c0,  // ret
  };
  Guest_sigaction new_sa{};
  new_sa.guest_sa_sigaction = ToGuestAddr(&dummy_handler[0]);
  new_sa.sa_flags = SA_SIGINFO | SA_RESTART;

  int err = 0;
  ASSERT_TRUE(SetGuestSignalHandler(SIGUSR2, &new_sa, nullptr, &err));
  EXPECT_EQ(err, 0);

  Guest_sigaction queried{};
  ASSERT_TRUE(SetGuestSignalHandler(SIGUSR2, nullptr, &queried, &err));
  EXPECT_EQ(err, 0);
  EXPECT_EQ(queried.guest_sa_sigaction, new_sa.guest_sa_sigaction);
  EXPECT_EQ(queried.sa_flags, static_cast<unsigned long>(SA_SIGINFO | SA_RESTART));

  Guest_sigaction set_dfl{};
  set_dfl.guest_sa_sigaction = Guest_SIG_DFL;
  Guest_sigaction prev{};
  ASSERT_TRUE(SetGuestSignalHandler(SIGUSR2, &set_dfl, &prev, &err));
  EXPECT_EQ(err, 0);
  EXPECT_EQ(prev.guest_sa_sigaction, new_sa.guest_sa_sigaction);
  EXPECT_EQ(prev.sa_flags, static_cast<unsigned long>(SA_SIGINFO | SA_RESTART));
}

}  // namespace

}  // namespace berberis

#endif  // defined(__GLIBC__)
