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

// Results of Arm for FPCR.FZ.
// The operands are those of a random comparison with qemu (Cortex-A76) that differed before.

#include "fp_vectors_test.h"

namespace berberis {

namespace {

constexpr FpVector kFlush[] = {
    // fmul s0,s1,s2
    {{0x1e220820, 0xd503201f, 0xd503201f},
     0x01000000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x80000000, 0x0},
     0x8},
    // fmul s0,s1,s2
    {{0x1e220820, 0xd503201f, 0xd503201f},
     0x01000000,
     {0x3f1ab3c6a80a2972, 0xbd02c8b07f800000},
     {0x4603d2160a69f78a, 0x7f7fffffa8c9999d},
     {0xbf0d547eb98ba0df, 0xbe7d189e4f000000},
     {0x80000000, 0x0},
     0x8},
    // fdiv d0,d1,d2
    {{0x1e621820, 0xd503201f, 0xd503201f},
     0x01000000,
     {0x83e2a0bb609e8225, 0x80000000},
     {0x53afc802837ea65c, 0x2ebc1630df8c3e82},
     {0x4d2c4fcbcfc0e27, 0xa107aeb99d50bdba},
     {0x8000000000000000, 0x0},
     0x8},
    // fdiv d0,d1,d2
    {{0x1e621820, 0xd503201f, 0xd503201f},
     0x01000000,
     {0x99db51e2eb613a71, 0x18a769be8bb598f5},
     {0xf8fe471b78130356, 0x4dd71695d47d4e5b},
     {0x84, 0x5b6b3d7bfe290384},
     {0x0, 0x0},
     0x8},
    // fmulx s0,s1,s2
    {{0x5e22dc20, 0xd503201f, 0xd503201f},
     0x01000000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x80000000, 0x0},
     0x8},
    // fmulx s0,s1,s2
    {{0x5e22dc20, 0xd503201f, 0xd503201f},
     0x01000000,
     {0xb4, 0xd18a61b64dbad1c0},
     {0x12f934dc87f8fcb0, 0x89},
     {0xbe2ab8a42371c9fb, 0x5b},
     {0x80000000, 0x0},
     0x80},
    // fabd v0.2s,v1.2s,v2.2s
    {{0x2ea2d420, 0xd503201f, 0xd503201f},
     0x01000000,
     {0xb4, 0xd18a61b64dbad1c0},
     {0x12f934dc87f8fcb0, 0x89},
     {0xbe2ab8a42371c9fb, 0x5b},
     {0x12f934dc07f8fcb0, 0x0},
     0x80},
    // fabd v0.2s,v1.2s,v2.2s
    {{0x2ea2d420, 0xd503201f, 0xd503201f},
     0x01000000,
     {0x80, 0xbaf566dc30ccbb28},
     {0x8f53206ea3d2805f, 0xfde4647215d33724},
     {0x4e, 0x3b},
     {0xf53206e23d2805f, 0x0},
     0x80},
    // fmax s0,s1,s2
    {{0x1e224820, 0xd503201f, 0xd503201f},
     0x01000000,
     {0x19, 0x71c644ea584f4a3c},
     {0xff, 0x5bde4550ae50881e},
     {0xc7891c9b952a4e59, 0xaf13c5ffcb880eb6},
     {0x0, 0x0},
     0x80},
    // fmax s0,s1,s2
    {{0x1e224820, 0xd503201f, 0xd503201f},
     0x01000000,
     {0xa3, 0xee},
     {0x12, 0xe5f6ca8314767edc},
     {0x7589e21b8bc18427, 0x43fd91600c9aa35c},
     {0x0, 0x0},
     0x80},
    // fmin v0.2d,v1.2d,v2.2d
    {{0x4ee2f420, 0xd503201f, 0xd503201f},
     0x01000000,
     {0xb4, 0xd18a61b64dbad1c0},
     {0x12f934dc87f8fcb0, 0x89},
     {0xbe2ab8a42371c9fb, 0x5b},
     {0x0, 0xd18a61b64dbad1c0},
     0x80},
    // fmin v0.2d,v1.2d,v2.2d
    {{0x4ee2f420, 0xd503201f, 0xd503201f},
     0x01000000,
     {0x80, 0xbaf566dc30ccbb28},
     {0x8f53206ea3d2805f, 0xfde4647215d33724},
     {0x4e, 0x3b},
     {0x8f53206ea3d2805f, 0xfde4647215d33724},
     0x80},
    // fcmgt v0.2s,v1.2s,v2.2s
    {{0x2ea2e420, 0xd503201f, 0xd503201f},
     0x01000000,
     {0xb4, 0xd18a61b64dbad1c0},
     {0x12f934dc87f8fcb0, 0x89},
     {0xbe2ab8a42371c9fb, 0x5b},
     {0xffffffff, 0x0},
     0x80},
    // fcmgt v0.2s,v1.2s,v2.2s
    {{0x2ea2e420, 0xd503201f, 0xd503201f},
     0x01000000,
     {0x80, 0xbaf566dc30ccbb28},
     {0x8f53206ea3d2805f, 0xfde4647215d33724},
     {0x4e, 0x3b},
     {0xffffffffffffffff, 0x0},
     0x80},
    // fcvt s0,d1
    {{0x1e624020, 0xd503201f, 0xd503201f},
     0x01000000,
     {0x9bbd37c918eb719c, 0x58b4086e86d9691f},
     {0x310a9bea784b7704, 0xd7fcf61dfcf823e5},
     {0x481d48f038cfd3ca, 0x2b2f8a04f87e65a1},
     {0x80000000, 0x0},
     0x8},
    // fcvt s0,d1
    {{0x1e624020, 0xd503201f, 0xd503201f},
     0x01000000,
     {0x3380000077c26a16, 0xbe1d98abbf2a94d4},
     {0x98d656f409f44ff, 0xbed276c05b3da0fe},
     {0x855d99f7c03cf1d1, 0xe8701b57ff812345},
     {0x0, 0x0},
     0x8},
    // frecpe s0,s1
    {{0x5ea1d820, 0xd503201f, 0xd503201f},
     0x01000000,
     {0xb4, 0xd18a61b64dbad1c0},
     {0x12f934dc87f8fcb0, 0x89},
     {0xbe2ab8a42371c9fb, 0x5b},
     {0x7f800000, 0x0},
     0x82},
    // frecpe s0,s1
    {{0x5ea1d820, 0xd503201f, 0xd503201f},
     0x01000000,
     {0x80, 0xbaf566dc30ccbb28},
     {0x8f53206ea3d2805f, 0xfde4647215d33724},
     {0x4e, 0x3b},
     {0x7f800000, 0x0},
     0x82},
    // frecpe v0.2d,v1.2d
    {{0x4ee1d820, 0xd503201f, 0xd503201f},
     0x01000000,
     {0xb4, 0xd18a61b64dbad1c0},
     {0x12f934dc87f8fcb0, 0x89},
     {0xbe2ab8a42371c9fb, 0x5b},
     {0x7ff0000000000000, 0xae53600000000000},
     0x82},
    // frecpe v0.2d,v1.2d
    {{0x4ee1d820, 0xd503201f, 0xd503201f},
     0x01000000,
     {0x80, 0xbaf566dc30ccbb28},
     {0x8f53206ea3d2805f, 0xfde4647215d33724},
     {0x4e, 0x3b},
     {0x7ff0000000000000, 0xc4e7f00000000000},
     0x82},
    // frsqrte s0,s1
    {{0x7ea1d820, 0xd503201f, 0xd503201f},
     0x01000000,
     {0xb4, 0xd18a61b64dbad1c0},
     {0x12f934dc87f8fcb0, 0x89},
     {0xbe2ab8a42371c9fb, 0x5b},
     {0x7f800000, 0x0},
     0x82},
    // frsqrte s0,s1
    {{0x7ea1d820, 0xd503201f, 0xd503201f},
     0x01000000,
     {0x80, 0xbaf566dc30ccbb28},
     {0x8f53206ea3d2805f, 0xfde4647215d33724},
     {0x4e, 0x3b},
     {0x7f800000, 0x0},
     0x82},
    // frecpx d0,d1
    {{0x5ee1f820, 0xd503201f, 0xd503201f},
     0x01000000,
     {0xb4, 0xd18a61b64dbad1c0},
     {0x12f934dc87f8fcb0, 0x89},
     {0xbe2ab8a42371c9fb, 0x5b},
     {0x7fe0000000000000, 0x0},
     0x80},
    // frecpx d0,d1
    {{0x5ee1f820, 0xd503201f, 0xd503201f},
     0x01000000,
     {0x80, 0xbaf566dc30ccbb28},
     {0x8f53206ea3d2805f, 0xfde4647215d33724},
     {0x4e, 0x3b},
     {0x7fe0000000000000, 0x0},
     0x80},
    // fcvt h0,s1
    {{0x1e23c020, 0xd503201f, 0xd503201f},
     0x01000000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x0, 0x0},
     0x18},
    // fcvt h0,s1
    {{0x1e23c020, 0xd503201f, 0xd503201f},
     0x01000000,
     {0x9bbd37c918eb719c, 0x58b4086e86d9691f},
     {0x310a9bea784b7704, 0xd7fcf61dfcf823e5},
     {0x481d48f038cfd3ca, 0x2b2f8a04f87e65a1},
     {0x0, 0x0},
     0x18},
};

}  // namespace

TEST_F(Arm64FpVectorTest, Flush) {
  for (const FpVector& v : kFlush) Check(v);
}

}  // namespace berberis
