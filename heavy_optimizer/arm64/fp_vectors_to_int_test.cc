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

// Results of Arm for floating point to integer: rounding, IOC and IXC.
// The operands are those of a random comparison with qemu (Cortex-A76) that differed before.

#include "fp_vectors_test.h"

namespace berberis {

namespace {

constexpr FpVector kToInt[] = {
    // fcvtns x9,s1; fmov d0,x9
    {{0x9e200029, 0x9e670120, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x7fffffffffffffff, 0x0},
     0x1},
    // fcvtnu v0.2s,v1.2s
    {{0x2e21a820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xffffffff, 0x0},
     0x1},
    // fcvtnu v0.2s,v1.2s
    {{0x2e21a820, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xffffffff, 0x0},
     0x1},
    // fcvtnu v0.2s,v1.2s
    {{0x2e21a820, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xffffffff, 0x0},
     0x1},
    // fcvtnu v0.2s,v1.2s
    {{0x2e21a820, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xffffffff, 0x0},
     0x1},
    // fcvtas w9,d1; fmov d0,x9
    {{0x1e640029, 0x9e670120, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x80000000, 0x0},
     0x1},
    // fcvtau v0.2d,v1.2d
    {{0x6e61c820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x0, 0x0},
     0x11},
    // fcvtau v0.2d,v1.2d
    {{0x6e61c820, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x0, 0x0},
     0x11},
    // fcvtau v0.2d,v1.2d
    {{0x6e61c820, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x0, 0x0},
     0x11},
    // fcvtau v0.2d,v1.2d
    {{0x6e61c820, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x0, 0x0},
     0x11},
    // fcvtps x9,d1; fmov d0,x9
    {{0x9e680029, 0x9e670120, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x8000000000000000, 0x0},
     0x1},
    // fcvtms v0.4s,v1.4s
    {{0x4e21b820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x800000007fffffff, 0xffffffff00000000},
     0x11},
    // fcvtms v0.4s,v1.4s
    {{0x4e21b820, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x800000007fffffff, 0xffffffff00000000},
     0x11},
    // fcvtms v0.4s,v1.4s
    {{0x4e21b820, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x800000007fffffff, 0xffffffff00000000},
     0x11},
    // fcvtms v0.4s,v1.4s
    {{0x4e21b820, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x800000007fffffff, 0xffffffff00000000},
     0x11},
    // fcvtzs w9,s1; fmov d0,x9
    {{0x1e380029, 0x9e670120, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x7fffffff, 0x0},
     0x1},
    // fcvtzu x9,d1; fmov d0,x9
    {{0x9e790029, 0x9e670120, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x0, 0x0},
     0x1},
    // fcvtzs x9,s1,#13; fmov d0,x9
    {{0x9e18cc29, 0x9e670120, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x7fffffffffffffff, 0x0},
     0x1},
    // fcvtzs v0.2d,v1.2d,#20
    {{0x4f6cfc20, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x8000000000000000, 0x0},
     0x11},
    // fcvtzu v0.2d,v1.2d
    {{0x6ee1b820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x0, 0x0},
     0x11},
    // fcvtzu v0.2d,v1.2d
    {{0x6ee1b820, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x0, 0x0},
     0x11},
    // fcvtzu v0.2d,v1.2d
    {{0x6ee1b820, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x0, 0x0},
     0x11},
    // fcvtzu v0.2d,v1.2d
    {{0x6ee1b820, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x0, 0x0},
     0x11},
};

}  // namespace

TEST_F(Arm64FpVectorTest, ToInt) {
  for (const FpVector& v : kToInt) Check(v);
}

}  // namespace berberis
