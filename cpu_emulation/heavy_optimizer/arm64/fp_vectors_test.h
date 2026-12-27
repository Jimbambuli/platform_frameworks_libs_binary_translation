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

#ifndef BERBERIS_HEAVY_OPTIMIZER_ARM64_FP_VECTORS_TEST_H_
#define BERBERIS_HEAVY_OPTIMIZER_ARM64_FP_VECTORS_TEST_H_

// Floating-point instructions with the result and the FPSR an Arm processor gives, run by the
// interpreter and by both translators. The differential fuzzers only tell that the tiers agree.

#include "gtest/gtest.h"

#include <xmmintrin.h>

#include <cstdint>
#include <cstring>
#include <tuple>

#include "berberis/assembler/machine_code.h"
#include "berberis/guest_state/guest_addr.h"
#include "berberis/guest_state/guest_state.h"
#include "berberis/heavy_optimizer/arm64/heavy_optimize_region.h"
#include "berberis/interpreter/arm64/interpreter.h"
#include "berberis/lite_translator/lite_translate_region.h"
#include "berberis/runtime_primitives/translation_cache.h"
#include "berberis/test_utils/scoped_exec_region.h"
#include "berberis/test_utils/testing_run_generated_code.h"

namespace berberis {

constexpr uint32_t kAnyFpsr = ~uint32_t{0};

struct FpVector {
  uint32_t code[3];  // v0 = f(v1, v2, v3), filled up with NOPs
  uint32_t fpcr;
  uint64_t n[2], m[2], a[2], result[2];
  uint32_t fpsr;
};

class Arm64FpVectorTest : public ::testing::Test {
 protected:
  void SetUp() override { mxcsr_ = _mm_getcsr(); }
  void TearDown() override { _mm_setcsr(mxcsr_); }

  void Check(const FpVector& v) {
    code_[0] = 0xd51b4400;  // msr fpcr, x0
    code_[1] = 0xd51b443f;  // msr fpsr, xzr
    memcpy(code_ + 2, v.code, sizeof(v.code));
    code_[5] = 0xd53b4422;  // mrs x2, fpsr
    for (Tier tier : {kInterpreter, kLite, kHeavy}) {
      // The translators keep the host's NaN under FPCR.DN and its exception flags (see
      // LiteTranslator::FpNaNGuardSources): there only values in the other modes are compared.
      if (tier != kInterpreter && (v.fpcr & (1u << 25))) continue;
      if (!Run(v, tier)) continue;
      const uint64_t* got = reinterpret_cast<const uint64_t*>(&state_.cpu.v[0]);
      const char* name = tier == kInterpreter ? "interpreter" : tier == kLite ? "lite" : "heavy";
      EXPECT_TRUE(got[0] == v.result[0] && got[1] == v.result[1])
          << name << std::hex << " insn " << v.code[0] << " fpcr " << v.fpcr << " v1 " << v.n[1]
          << ":" << v.n[0] << " v2 " << v.m[1] << ":" << v.m[0] << " got " << got[1] << ":"
          << got[0] << " want " << v.result[1] << ":" << v.result[0];
      if (tier == kInterpreter && v.fpsr != kAnyFpsr) {
        EXPECT_EQ(state_.cpu.x[2], v.fpsr)
            << name << std::hex << " insn " << v.code[0] << " fpcr " << v.fpcr << " v1 " << v.n[1]
            << ":" << v.n[0] << " v2 " << v.m[1] << ":" << v.m[0];
      }
    }
  }

 private:
  enum Tier { kInterpreter, kLite, kHeavy };

  // False if the translator leaves the instruction to the interpreter.
  bool Run(const FpVector& v, Tier tier) {
    const GuestAddr start = ToGuestAddr(code_);
    const GuestAddr begin = start + 8;
    const GuestAddr end = begin + sizeof(v.code);
    memset(&state_.cpu, 0, sizeof(state_.cpu));
    state_.cpu.x[0] = v.fpcr;
    memcpy(&state_.cpu.v[1], v.n, 16);
    memcpy(&state_.cpu.v[2], v.m, 16);
    memcpy(&state_.cpu.v[3], v.a, 16);
    state_.cpu.insn_addr = start;
    _mm_setcsr(mxcsr_ & ~0x3fu);
    InterpretInsn(&state_);
    InterpretInsn(&state_);
    if (tier != kInterpreter) {
      MachineCode machine_code;
      GuestAddr stop;
      bool ok;
      if (tier == kLite) {
        std::tie(ok, stop) = TryLiteTranslateRegion(
            begin, &machine_code, LiteTranslateParams{.end_pc = end, .allow_dispatch = false});
      } else {
        size_t count;
        std::tie(stop, ok, count) =
            HeavyOptimizeRegion(begin, &machine_code, HeavyOptimizeParams{.end_pc = end});
      }
      if (!ok || stop != end) return false;
      TranslationCache::GetInstance()->InvalidateGuestRange(start, start + sizeof(code_));
      ScopedExecRegion exec(&machine_code);
      TestingRunGeneratedCode(&state_, exec.get(), end);
    }
    // What a guard of the translated code left to the interpreter, and MRS.
    for (int i = 0; i < 8 && state_.cpu.insn_addr < start + sizeof(code_); ++i) {
      InterpretInsn(&state_);
    }
    return true;
  }

  ThreadState state_{};
  uint32_t code_[6]{};
  uint32_t mxcsr_ = 0;
};

}  // namespace berberis

#endif  // BERBERIS_HEAVY_OPTIMIZER_ARM64_FP_VECTORS_TEST_H_
