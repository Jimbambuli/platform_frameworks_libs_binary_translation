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

// Results of Arm for double-precision FMA: rounding mode and flags.
// The operands are those of a random comparison with qemu (Cortex-A76) that differed before.

#include "fp_vectors_test.h"

namespace berberis {

namespace {

constexpr FpVector kFma[] = {
    // fmadd d0,d1,d2,d3
    {{0x1f420c20, 0xd503201f, 0xd503201f},
     0x00000000,
     {0x27278ee94111039a, 0x3597de0e5e77e6d7},
     {0x800fffffffffffff, 0xbf6a67373965a0f9},
     {0x10000000000000, 0xc0cdd64bcc049f22},
     {0x10000000000000, 0x0},
     0x18},
    // fmadd d0,d1,d2,d3
    {{0x1f420c20, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xe6b46dff9dead852, 0x0},
     0x10},
    // fmadd d0,d1,d2,d3
    {{0x1f420c20, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0xd1a7b139e40263f9, 0x0},
     0x10},
    // fmadd d0,d1,d2,d3
    {{0x1f420c20, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xe6b46dff9dead852, 0x0},
     0x10},
    // fmsub d0,d1,d2,d3
    {{0x1f428c20, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x51a7b139e40263f9, 0x0},
     0x10},
    // fmsub d0,d1,d2,d3
    {{0x1f428c20, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x66b46dff9dead852, 0x0},
     0x10},
    // fmsub d0,d1,d2,d3
    {{0x1f428c20, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x66b46dff9dead852, 0x0},
     0x10},
    // fnmadd d0,d1,d2,d3
    {{0x1f620c20, 0xd503201f, 0xd503201f},
     0x00000000,
     {0x27278ee94111039a, 0x3597de0e5e77e6d7},
     {0x800fffffffffffff, 0xbf6a67373965a0f9},
     {0x10000000000000, 0xc0cdd64bcc049f22},
     {0x8010000000000000, 0x0},
     0x18},
    // fnmadd d0,d1,d2,d3
    {{0x1f620c20, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x51a7b139e40263f9, 0x0},
     0x10},
    // fnmadd d0,d1,d2,d3
    {{0x1f620c20, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x66b46dff9dead852, 0x0},
     0x10},
    // fnmadd d0,d1,d2,d3
    {{0x1f620c20, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x66b46dff9dead852, 0x0},
     0x10},
    // fnmsub d0,d1,d2,d3
    {{0x1f628c20, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xe6b46dff9dead852, 0x0},
     0x10},
    // fnmsub d0,d1,d2,d3
    {{0x1f628c20, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0xd1a7b139e40263f9, 0x0},
     0x10},
    // fnmsub d0,d1,d2,d3
    {{0x1f628c20, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xe6b46dff9dead852, 0x0},
     0x10},
    // mov v0.16b,v3.16b; fmla v0.2d,v1.2d,v2.2d
    {{0x4ea31c60, 0x4e62cc20, 0xd503201f},
     0x00000000,
     {0x71d8f8d6a94b6218, 0xc2062a2cf656654e},
     {0xfff8123456789abc, 0x43f0000000000000},
     {0xfff0123456789abc, 0x43e0000000000000},
     {0xfff8123456789abc, 0xc6062a2cf652654e},
     0x1},
    // mov v0.16b,v3.16b; fmla v0.2d,v1.2d,v2.2d
    {{0x4ea31c60, 0x4e62cc20, 0xd503201f},
     0x00400000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xe6b46dff9dead852, 0x9247af6712b321db},
     0x10},
    // mov v0.16b,v3.16b; fmla v0.2d,v1.2d,v2.2d
    {{0x4ea31c60, 0x4e62cc20, 0xd503201f},
     0x00800000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xe6b46dff9dead853, 0x9247af6712b321dc},
     0x10},
    // mov v0.16b,v3.16b; fmla v0.2d,v1.2d,v2.2d
    {{0x4ea31c60, 0x4e62cc20, 0xd503201f},
     0x00c00000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xe6b46dff9dead852, 0x9247af6712b321db},
     0x10},
    // mov v0.16b,v3.16b; fmls v0.2d,v1.2d,v2.2d
    {{0x4ea31c60, 0x4ee2cc20, 0xd503201f},
     0x00000000,
     {0x71d8f8d6a94b6218, 0xc2062a2cf656654e},
     {0xfff8123456789abc, 0x43f0000000000000},
     {0xfff0123456789abc, 0x43e0000000000000},
     {0xfff8123456789abc, 0x46062a2cf65a654e},
     0x1},
    // mov v0.16b,v3.16b; fmls v0.2d,v1.2d,v2.2d
    {{0x4ea31c60, 0x4ee2cc20, 0xd503201f},
     0x00400000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x66b46dff9dead853, 0x1247af6712b321dc},
     0x10},
    // mov v0.16b,v3.16b; fmls v0.2d,v1.2d,v2.2d
    {{0x4ea31c60, 0x4ee2cc20, 0xd503201f},
     0x00800000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x66b46dff9dead852, 0x1247af6712b321db},
     0x10},
    // mov v0.16b,v3.16b; fmls v0.2d,v1.2d,v2.2d
    {{0x4ea31c60, 0x4ee2cc20, 0xd503201f},
     0x00c00000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x66b46dff9dead852, 0x1247af6712b321db},
     0x10},
};

}  // namespace

TEST_F(Arm64FpVectorTest, Fma) {
  for (const FpVector& v : kFma) Check(v);
}

}  // namespace berberis
