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

#include <sys/syscall.h>
#include <unistd.h>

#include <cerrno>
#include <cstdint>
#include <memory>

#include "berberis/guest_os_primitives/guest_thread.h"
#include "berberis/guest_state/guest_state.h"
#include "berberis/kernel_api/run_guest_syscall.h"

namespace berberis {

namespace {

constexpr uint64_t kArm64NrPrctl = 167;
constexpr uint64_t kArm64NrGettid = 178;

int64_t Syscall(uint64_t x8, uint64_t arg0 = 0, uint64_t arg1 = 0) {
  ThreadState state{};
  std::unique_ptr<GuestThread, decltype(&GuestThread::Destroy)> guest_thread(
      GuestThread::CreateForTest(&state), GuestThread::Destroy);
  state.thread = guest_thread.get();
  state.cpu.x[8] = x8;
  state.cpu.x[0] = arg0;
  state.cpu.x[1] = arg1;
  RunGuestSyscall(&state);
  return static_cast<int64_t>(state.cpu.x[0]);
}

// The kernel takes the number from w8 and ignores the upper half of x8.
TEST(Arm64SyscallAbiTest, NumberIsW8) {
  EXPECT_EQ(Syscall(kArm64NrGettid), syscall(SYS_gettid));
  EXPECT_EQ(Syscall(0xdeadbeef'00000000 | kArm64NrGettid), syscall(SYS_gettid));
}

TEST(Arm64SyscallAbiTest, TaggedAddressAbiStaysOff) {
  constexpr uint64_t kSetTaggedAddrCtrl = 55;
  constexpr uint64_t kGetTaggedAddrCtrl = 56;
  EXPECT_EQ(Syscall(kArm64NrPrctl, kGetTaggedAddrCtrl), 0);
  EXPECT_EQ(Syscall(kArm64NrPrctl, kSetTaggedAddrCtrl, 0), 0);
  EXPECT_EQ(Syscall(kArm64NrPrctl, kSetTaggedAddrCtrl, 1), -EINVAL);
}

}  // namespace

}  // namespace berberis
