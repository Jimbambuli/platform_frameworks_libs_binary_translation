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

// Results of Arm for half precision: one rounding, in the mode of FPCR.
// The operands are those of a random comparison with qemu (Cortex-A76) that differed before.

#include "fp_vectors_test.h"

namespace berberis {

namespace {

constexpr FpVector kHalf[] = {
    // fcvt h0,s1
    {{0x1e23c020, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x0, 0x0},
     0x18},
    // fcvt h0,s1
    {{0x1e23c020, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x1, 0x0},
     0x18},
    // fcvt h0,s1
    {{0x1e23c020, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x0, 0x0},
     0x18},
    // fcvt h0,s1
    {{0x1e23c020, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x0, 0x0},
     0x18},
    // fcvt h0,s1
    {{0x1e23c020, 0xd503201f, 0xd503201f},
     0x02000000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x0, 0x0},
     0x18},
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
     0x00400000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xfbff, 0x0},
     0x14},
    // fcvt h0,d1
    {{0x1e63c020, 0xd503201f, 0xd503201f},
     0x00800000,
     {0x9bbd37c918eb719c, 0x58b4086e86d9691f},
     {0x310a9bea784b7704, 0xd7fcf61dfcf823e5},
     {0x481d48f038cfd3ca, 0x2b2f8a04f87e65a1},
     {0x8001, 0x0},
     0x18},
    // fcvt h0,d1
    {{0x1e63c020, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xfbff, 0x0},
     0x14},
    // fcvt h0,d1
    {{0x1e63c020, 0xd503201f, 0xd503201f},
     0x02000000,
     {0xc4ba2b54e905dbe4, 0xbff0000000000000},
     {0x39cd6b92bf9ba1f0, 0x417ac18fd89e5986},
     {0x609cca868ceccb8a, 0xbf2ee78bb6ffecb1},
     {0xfc00, 0x0},
     0x14},
    // fcvt s0,h1
    {{0x1ee24020, 0xd503201f, 0xd503201f},
     0x00000000,
     {0x779256b7209ffc6b, 0x86dffd7e9a331743},
     {0x5, 0x28a20d3360caba11},
     {0x83, 0x3b74d3c2fb4bf7ed},
     {0xffcd6000, 0x0},
     0x1},
    // fcvtl2 v0.4s,v1.8h
    {{0x4e217820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xaba799af8e84fa35, 0xfc8eb7e6844942d9},
     {0x13df33eaf33e9bd5, 0x3ac7c4a839f328ba},
     {0xf54323b1180d9d3a, 0x8000000000000000},
     {0xb8892000405b2000, 0xffd1c000befcc000},
     0x1},
    // mov v0.16b,v3.16b; fcvtn2 v0.8h,v1.4s
    {{0x4ea31c60, 0x4e216820, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x3ab8f9dc943b8a08, 0x9152fe09fc007c00},
     0x15},
    // mov v0.16b,v3.16b; fcvtn2 v0.8h,v1.4s
    {{0x4ea31c60, 0x4e216820, 0xd503201f},
     0x00400000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x3ab8f9dc943b8a08, 0x9152fe09fbff7c00},
     0x15},
    // mov v0.16b,v3.16b; fcvtn2 v0.8h,v1.4s
    {{0x4ea31c60, 0x4e216820, 0xd503201f},
     0x00800000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x3ab8f9dc943b8a08, 0x9153fe09fc007c00},
     0x15},
    // mov v0.16b,v3.16b; fcvtn2 v0.8h,v1.4s
    {{0x4ea31c60, 0x4e216820, 0xd503201f},
     0x00c00000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x3ab8f9dc943b8a08, 0x9152fe09fbff7c00},
     0x15},
    // mov v0.16b,v3.16b; fcvtn2 v0.8h,v1.4s
    {{0x4ea31c60, 0x4e216820, 0xd503201f},
     0x02000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x3ab8f9dc943b8a08, 0x91527e00fc007c00},
     0x15},
};

}  // namespace

TEST_F(Arm64FpVectorTest, Half) {
  for (const FpVector& v : kHalf) Check(v);
}

}  // namespace berberis
