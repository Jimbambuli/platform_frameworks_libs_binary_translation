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

// Results of Arm for FRINT: rounding mode, inexact flag, signalling NaN.
// The operands are those of a random comparison with qemu (Cortex-A76) that differed before.

#include "fp_vectors_test.h"

namespace berberis {

namespace {

constexpr FpVector kFrint[] = {
    // frinta s0,s1
    {{0x1e264020, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x0, 0x0},
     0x0},
    // frinta s0,s1
    {{0x1e264020, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x0, 0x0},
     0x0},
    // frinta s0,s1
    {{0x1e264020, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x0, 0x0},
     0x0},
    // frinta s0,s1
    {{0x1e264020, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x0, 0x0},
     0x0},
    // frintn d0,d1
    {{0x1e644020, 0xd503201f, 0xd503201f},
     0x00400000,
     {0x3380000077c26a16, 0xbe1d98abbf2a94d4},
     {0x98d656f409f44ff, 0xbed276c05b3da0fe},
     {0x855d99f7c03cf1d1, 0xe8701b57ff812345},
     {0x0, 0x0},
     0x0},
    // frintn d0,d1
    {{0x1e644020, 0xd503201f, 0xd503201f},
     0x00800000,
     {0x9bbd37c918eb719c, 0x58b4086e86d9691f},
     {0x310a9bea784b7704, 0xd7fcf61dfcf823e5},
     {0x481d48f038cfd3ca, 0x2b2f8a04f87e65a1},
     {0x8000000000000000, 0x0},
     0x0},
    // frintn d0,d1
    {{0x1e644020, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xc11f3a7acbd0959a, 0xfd8cb9a4315aecd6},
     {0x39f9ba6088a28a90, 0xaeaacfddbe425f9b},
     {0xf774a06e64f0adcb, 0x8005c1c2baa3af9a},
     {0xc11f3a7c00000000, 0x0},
     0x0},
    // frintz v0.2s,v1.2s
    {{0x0ea19820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xff812345b3545b1f, 0xcf0000009332a778},
     {0xbe139c5c23fa991, 0x118cde151},
     {0xc73bf92b21898e91, 0x1c65c516bbe66fb9},
     {0xffc1234580000000, 0x0},
     0x1},
    // frintz v0.2s,v1.2s
    {{0x0ea19820, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xff812345b3545b1f, 0xcf0000009332a778},
     {0xbe139c5c23fa991, 0x118cde151},
     {0xc73bf92b21898e91, 0x1c65c516bbe66fb9},
     {0xffc1234580000000, 0x0},
     0x1},
    // frintz v0.2s,v1.2s
    {{0x0ea19820, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xff812345b3545b1f, 0xcf0000009332a778},
     {0xbe139c5c23fa991, 0x118cde151},
     {0xc73bf92b21898e91, 0x1c65c516bbe66fb9},
     {0xffc1234580000000, 0x0},
     0x1},
    // frintz v0.2s,v1.2s
    {{0x0ea19820, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xff812345b3545b1f, 0xcf0000009332a778},
     {0xbe139c5c23fa991, 0x118cde151},
     {0xc73bf92b21898e91, 0x1c65c516bbe66fb9},
     {0xffc1234580000000, 0x0},
     0x1},
    // frintx v0.2d,v1.2d
    {{0x6e619820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0x7ff0000000000001, 0x40fe4ba71786db77},
     {0x45854547ac86b72c, 0x4330000000000001},
     {0xc65f7cbb0aade0f5, 0x41dab929e0c85aba},
     {0x7ff8000000000001, 0x40fe4ba000000000},
     0x11},
    // frintx v0.2d,v1.2d
    {{0x6e619820, 0xd503201f, 0xd503201f},
     0x00400000,
     {0x7ff0000000000001, 0x40fe4ba71786db77},
     {0x45854547ac86b72c, 0x4330000000000001},
     {0xc65f7cbb0aade0f5, 0x41dab929e0c85aba},
     {0x7ff8000000000001, 0x40fe4bb000000000},
     0x11},
    // frintx v0.2d,v1.2d
    {{0x6e619820, 0xd503201f, 0xd503201f},
     0x00800000,
     {0x7ff0000000000001, 0x40fe4ba71786db77},
     {0x45854547ac86b72c, 0x4330000000000001},
     {0xc65f7cbb0aade0f5, 0x41dab929e0c85aba},
     {0x7ff8000000000001, 0x40fe4ba000000000},
     0x11},
    // frintx v0.2d,v1.2d
    {{0x6e619820, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0x7ff0000000000001, 0x40fe4ba71786db77},
     {0x45854547ac86b72c, 0x4330000000000001},
     {0xc65f7cbb0aade0f5, 0x41dab929e0c85aba},
     {0x7ff8000000000001, 0x40fe4ba000000000},
     0x11},
    // frinti s0,s1
    {{0x1e27c020, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x0, 0x0},
     0x0},
    // frinti s0,s1
    {{0x1e27c020, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x3f800000, 0x0},
     0x0},
    // frinti s0,s1
    {{0x1e27c020, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x0, 0x0},
     0x0},
    // frinti s0,s1
    {{0x1e27c020, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0x0, 0x0},
     0x0},
    // frintn v0.2s,v1.2s
    {{0x0e218820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xff812345b3545b1f, 0xcf0000009332a778},
     {0xbe139c5c23fa991, 0x118cde151},
     {0xc73bf92b21898e91, 0x1c65c516bbe66fb9},
     {0xffc1234580000000, 0x0},
     0x1},
    // frintn v0.2s,v1.2s
    {{0x0e218820, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xdfb8f095206cee2f, 0x3be91ec75acfa4b9},
     {0x31de663c98ea34ab, 0x3d5dde8c8f94264f},
     {0x3fff6ee3f42b8bb2, 0x41b61a03252321ba},
     {0xdfb8f09500000000, 0x0},
     0x0},
    // frintn v0.2s,v1.2s
    {{0x0e218820, 0xd503201f, 0xd503201f},
     0x00800000,
     {0x9bbd37c918eb719c, 0x58b4086e86d9691f},
     {0x310a9bea784b7704, 0xd7fcf61dfcf823e5},
     {0x481d48f038cfd3ca, 0x2b2f8a04f87e65a1},
     {0x8000000000000000, 0x0},
     0x0},
    // frintn v0.2s,v1.2s
    {{0x0e218820, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xffc12345c6efb3b3, 0x7708d3174cf93e16},
     {0xf7e7eae73fc00000, 0xf3991738e81fb138},
     {0x38360b0e8b522061, 0x3acb1d923a512baa},
     {0xffc12345c6efb400, 0x0},
     0x0},
    // frinta v0.2d,v1.2d
    {{0x6e618820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xe79eb6f47f800000, 0x8000000000000000},
     0x0},
    // frinta v0.2d,v1.2d
    {{0x6e618820, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xe79eb6f47f800000, 0x8000000000000000},
     0x0},
    // frinta v0.2d,v1.2d
    {{0x6e618820, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xe79eb6f47f800000, 0x8000000000000000},
     0x0},
    // frinta v0.2d,v1.2d
    {{0x6e618820, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xe79eb6f47f800000, 0x8000000000000000},
     0x0},
    // frinti v0.4s,v1.4s
    {{0x6ea19820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xe79eb6f47f800000, 0x80000000ffc12345},
     0x1},
    // frinti v0.4s,v1.4s
    {{0x6ea19820, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xe79eb6f47f800000, 0x80000000ffc12345},
     0x1},
    // frinti v0.4s,v1.4s
    {{0x6ea19820, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xe79eb6f47f800000, 0xbf800000ffc12345},
     0x1},
    // frinti v0.4s,v1.4s
    {{0x6ea19820, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0xe79eb6f47f800000, 0x80000000ffc12345},
     0x1},
};

}  // namespace

TEST_F(Arm64FpVectorTest, Frint) {
  for (const FpVector& v : kFrint) Check(v);
}

}  // namespace berberis
