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

// Results of Arm for vector UCVTF to single precision: one rounding.
// The operands are those of a random comparison with qemu (Cortex-A76) that differed before.

#include "fp_vectors_test.h"

namespace berberis {

namespace {

constexpr FpVector kUcvtf[] = {
    // ucvtf v0.2s,v1.2s
    {{0x2e21d820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x4f5fb8f14e01b3b9, 0x0},
     kAnyFpsr},
    // ucvtf v0.2s,v1.2s
    {{0x2e21d820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xbfa69d5b56a1cc45, 0xb9cf4c1a76f6a433},
     {0x7ff0000000000000, 0x896a97c9ec9e202f},
     {0xb9a215b7dadc127b, 0x2be6aebccf0331e1},
     {0x4f3fa69d4ead4399, 0x0},
     kAnyFpsr},
    // ucvtf v0.2s,v1.2s
    {{0x2e21d820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0x83e2a0bb609e8225, 0x80000000},
     {0x53afc802837ea65c, 0x2ebc1630df8c3e82},
     {0x4d2c4fcbcfc0e27, 0xa107aeb99d50bdba},
     {0x4f03e2a14ec13d04, 0x0},
     kAnyFpsr},
    // ucvtf v0.2s,v1.2s
    {{0x2e21d820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xecc2e682cbc9cacf, 0xbe89dd7b3a83da30},
     {0x3c61bd3b41e19220, 0x33800000cf000000},
     {0xc9724e9a659358e5, 0x7fcd7f3fc19c95de},
     {0x4f6cc2e74f4bc9cb, 0x0},
     kAnyFpsr},
    // ucvtf v0.4s,v1.4s
    {{0x6e21d820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x4f5fb8f14e01b3b9, 0x4e6fa47b4eb59f49},
     kAnyFpsr},
    // ucvtf v0.4s,v1.4s
    {{0x6e21d820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0x3380000077c26a16, 0xbe1d98abbf2a94d4},
     {0x98d656f409f44ff, 0xbed276c05b3da0fe},
     {0x855d99f7c03cf1d1, 0xe8701b57ff812345},
     {0x4e4e00004eef84d4, 0x4f3e1d994f3f2a95},
     kAnyFpsr},
    // ucvtf v0.4s,v1.4s
    {{0x6e21d820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xe2e40f0e1f651b07, 0xbace33474f000000},
     {0x3a9a6637aff729ef, 0xbb84a2b23cfc4c3b},
     {0x7f7fffff00000000, 0x807fffff3f800000},
     {0x4f62e40f4dfb28d8, 0x4f3ace334e9e0000},
     kAnyFpsr},
    // ucvtf v0.4s,v1.4s
    {{0x6e21d820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xb80a69354a0dd9b0, 0x7056eaf886e4b0bc},
     {0x471b35165233a67e, 0xb9037a4977c3fab0},
     {0xff800000391d330b, 0x262772577674b1f0},
     {0x4f380a694e941bb3, 0x4ee0add64f06e4b1},
     kAnyFpsr},
};

}  // namespace

TEST_F(Arm64FpVectorTest, Ucvtf) {
  for (const FpVector& v : kUcvtf) Check(v);
}

}  // namespace berberis
