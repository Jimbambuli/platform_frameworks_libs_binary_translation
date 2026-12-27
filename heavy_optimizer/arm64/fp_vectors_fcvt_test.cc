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

// Results of Arm for FCVT between single and double precision.
// The operands are those of a random comparison with qemu (Cortex-A76) that differed before.

#include "fp_vectors_test.h"

namespace berberis {

namespace {

constexpr FpVector kFcvt[] = {
    // fcvtxn s0,d1
    {{0x7e616820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xff7fffff, 0x0},
     0x14},
    // fcvtxn s0,d1
    {{0x7e616820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0xff7fffff, 0x0},
     0x14},
    // fcvt s0,d1
    {{0x1e624020, 0xd503201f, 0xd503201f},
     0x02000000,
     {0xffffffffffffffff, 0xf726ebe356f6a75a},
     {0x834e7d0ee4765ab9, 0xeba68e2e3d460298},
     {0x7311df831c484a39, 0xe3},
     {0x7fc00000, 0x0},
     0x0},
    // fcvt s0,d1
    {{0x1e624020, 0xd503201f, 0xd503201f},
     0x02000000,
     {0xfff0123456789abc, 0x7fefffffffffffff},
     {0xd3fac36157e67d78, 0xcbbfc2606706130},
     {0xc0ee23e83b648c7e, 0xbf6de68e12c0a1e2},
     {0x7fc00000, 0x0},
     0x1},
    // fcvt h0,d1
    {{0x1e63c020, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xc4ba2b54e905dbe4, 0xbff0000000000000},
     {0x39cd6b92bf9ba1f0, 0x417ac18fd89e5986},
     {0x609cca868ceccb8a, 0xbf2ee78bb6ffecb1},
     {0xfc00, 0x0},
     0x14},
    // fcvt h0,d1
    {{0x1e63c020, 0xd503201f, 0xd503201f},
     0x00000000,
     {0x3fafd7536d67c826, 0xbfa72dc8a186a342},
     {0xb105076ac3e9d0fd, 0x69f530c0f7840a2a},
     {0xcedc6c2a96bceb69, 0xc302149329a72284},
     {0x2bf6, 0x0},
     0x10},
    // fcvt h0,d1
    {{0x1e63c020, 0xd503201f, 0xd503201f},
     0x02000000,
     {0xc4ba2b54e905dbe4, 0xbff0000000000000},
     {0x39cd6b92bf9ba1f0, 0x417ac18fd89e5986},
     {0x609cca868ceccb8a, 0xbf2ee78bb6ffecb1},
     {0xfc00, 0x0},
     0x14},
    // fcvt h0,d1
    {{0x1e63c020, 0xd503201f, 0xd503201f},
     0x02000000,
     {0x3fafd7536d67c826, 0xbfa72dc8a186a342},
     {0xb105076ac3e9d0fd, 0x69f530c0f7840a2a},
     {0xcedc6c2a96bceb69, 0xc302149329a72284},
     {0x2bf6, 0x0},
     0x10},
    // fcvtn v0.2s,v1.2d
    {{0x0e616820, 0xd503201f, 0xd503201f},
     0x02000000,
     {0xffffffffffffffff, 0xf726ebe356f6a75a},
     {0x834e7d0ee4765ab9, 0xeba68e2e3d460298},
     {0x7311df831c484a39, 0xe3},
     {0xff8000007fc00000, 0x0},
     0x14},
    // fcvtn v0.2s,v1.2d
    {{0x0e616820, 0xd503201f, 0xd503201f},
     0x02000000,
     {0xd09f740197a80fb1, 0xffff0000ffff0000},
     {0x7, 0x4131cb83fb2a3b39},
     {0xb169551290723da8, 0x42c0766acc0f2201},
     {0x7fc00000ff800000, 0x0},
     0x14},
};

}  // namespace

TEST_F(Arm64FpVectorTest, Fcvt) {
  for (const FpVector& v : kFcvt) Check(v);
}

}  // namespace berberis
