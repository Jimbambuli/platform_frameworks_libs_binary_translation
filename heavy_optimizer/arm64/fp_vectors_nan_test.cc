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

// Results of Arm for Arm's choice among NaN operands and its default NaN.
// The operands are those of a random comparison with qemu (Cortex-A76) that differed before.

#include "fp_vectors_test.h"

namespace berberis {

namespace {

constexpr FpVector kNaN[] = {
    // fnmul s0,s1,s2
    {{0x1e228820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0x7fc000017fc00001, 0x80000000c3c59c83},
     {0x6a72f634d28204b7, 0x33800000c5fc12c2},
     {0x46ebc42f4d2282ad, 0x44f8a8493f000000},
     {0xffc00001, 0x0},
     0x0},
    // fnmul s0,s1,s2
    {{0x1e228820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0x800fffffffffffff, 0x4291dff0af2312c1},
     {0x3fe0000000000000, 0x41efd2b2e1eda3a2},
     {0xbd5763302d5e1cad, 0x7ff8000000000001},
     {0x7fffffff, 0x0},
     0x0},
    // fnmul s0,s1,s2
    {{0x1e228820, 0xd503201f, 0xd503201f},
     0x02000000,
     {0x7fc000017fc00001, 0x80000000c3c59c83},
     {0x6a72f634d28204b7, 0x33800000c5fc12c2},
     {0x46ebc42f4d2282ad, 0x44f8a8493f000000},
     {0xffc00000, 0x0},
     0x0},
    // fnmul s0,s1,s2
    {{0x1e228820, 0xd503201f, 0xd503201f},
     0x02000000,
     {0x800fffffffffffff, 0x4291dff0af2312c1},
     {0x3fe0000000000000, 0x41efd2b2e1eda3a2},
     {0xbd5763302d5e1cad, 0x7ff8000000000001},
     {0xffc00000, 0x0},
     0x0},
    // fnmul d0,d1,d2
    {{0x1e628820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0x7ff0000000000001, 0x40fe4ba71786db77},
     {0x45854547ac86b72c, 0x4330000000000001},
     {0xc65f7cbb0aade0f5, 0x41dab929e0c85aba},
     {0xfff8000000000001, 0x0},
     0x1},
    // fnmul d0,d1,d2
    {{0x1e628820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xffffffffffffffff, 0xf726ebe356f6a75a},
     {0x834e7d0ee4765ab9, 0xeba68e2e3d460298},
     {0x7311df831c484a39, 0xe3},
     {0x7fffffffffffffff, 0x0},
     0x0},
    // fnmul d0,d1,d2
    {{0x1e628820, 0xd503201f, 0xd503201f},
     0x02000000,
     {0x40fcb7cc3575dd88, 0x3d5690d37050c773},
     {0xfff0123456789abc, 0x4127def4dde5dcf2},
     {0x462d5c6c71faac61, 0xf88cb70ccf928f02},
     {0xfff8000000000000, 0x0},
     0x1},
    // fnmul d0,d1,d2
    {{0x1e628820, 0xd503201f, 0xd503201f},
     0x02000000,
     {0x7ff0000000000001, 0x40fe4ba71786db77},
     {0x45854547ac86b72c, 0x4330000000000001},
     {0xc65f7cbb0aade0f5, 0x41dab929e0c85aba},
     {0xfff8000000000000, 0x0},
     0x1},
    // fabd s0,s1,s2
    {{0x7ea2d420, 0xd503201f, 0xd503201f},
     0x02000000,
     {0x7fc000017fc00001, 0x80000000c3c59c83},
     {0x6a72f634d28204b7, 0x33800000c5fc12c2},
     {0x46ebc42f4d2282ad, 0x44f8a8493f000000},
     {0x7fc00000, 0x0},
     0x0},
    // fabd s0,s1,s2
    {{0x7ea2d420, 0xd503201f, 0xd503201f},
     0x02000000,
     {0x800fffffffffffff, 0x4291dff0af2312c1},
     {0x3fe0000000000000, 0x41efd2b2e1eda3a2},
     {0xbd5763302d5e1cad, 0x7ff8000000000001},
     {0x7fc00000, 0x0},
     0x0},
    // fabd v0.2d,v1.2d,v2.2d
    {{0x6ee2d420, 0xd503201f, 0xd503201f},
     0x02000000,
     {0xd5924a23e754b5fb, 0x12},
     {0x6cdc562e94cfde2b, 0xffffffffffffffff},
     {0x6d18b887ea77c5de, 0xe0a303a9f1644f0b},
     {0x6cdc562e94cfde2b, 0x7ff8000000000000},
     0x10},
    // fabd v0.2d,v1.2d,v2.2d
    {{0x6ee2d420, 0xd503201f, 0xd503201f},
     0x02000000,
     {0x40fcb7cc3575dd88, 0x3d5690d37050c773},
     {0xfff0123456789abc, 0x4127def4dde5dcf2},
     {0x462d5c6c71faac61, 0xf88cb70ccf928f02},
     {0x7ff8000000000000, 0x4127def4dde5dcf2},
     0x11},
    // faddp v0.2s,v1.2s,v2.2s
    {{0x2e22d420, 0xd503201f, 0xd503201f},
     0x00000000,
     {0x7fefffffffffffff, 0xbff0000000000000},
     {0x3c0c19cc7ea7bdc6, 0x42d473ea7071893e},
     {0x4036d5fe3d5f1039, 0x7ff8000000000001},
     {0x7ea7bdc6ffffffff, 0x0},
     0x10},
    // faddp v0.2s,v1.2s,v2.2s
    {{0x2e22d420, 0xd503201f, 0xd503201f},
     0x00000000,
     {0x7fefffffffffffff, 0x9eb0176f99a4c24},
     {0x467307de353c0434, 0xbf8f7e52057a743c},
     {0x7ff0000000000000, 0xb732a3fbc25c14d3},
     {0x467307deffffffff, 0x0},
     0x10},
    // faddp v0.2s,v1.2s,v2.2s
    {{0x2e22d420, 0xd503201f, 0xd503201f},
     0x02000000,
     {0xbfa69d5b56a1cc45, 0xb9cf4c1a76f6a433},
     {0x7ff0000000000000, 0x896a97c9ec9e202f},
     {0xb9a215b7dadc127b, 0x2be6aebccf0331e1},
     {0x7fc0000056a1cc45, 0x0},
     0x10},
    // faddp v0.2s,v1.2s,v2.2s
    {{0x2e22d420, 0xd503201f, 0xd503201f},
     0x02000000,
     {0xffc12345c6efb3b3, 0x7708d3174cf93e16},
     {0xf7e7eae73fc00000, 0xf3991738e81fb138},
     {0x38360b0e8b522061, 0x3acb1d923a512baa},
     {0xf7e7eae77fc00000, 0x0},
     0x10},
    // faddp v0.2d,v1.2d,v2.2d
    {{0x6e62d420, 0xd503201f, 0xd503201f},
     0x02000000,
     {0xd5924a23e754b5fb, 0x12},
     {0x6cdc562e94cfde2b, 0xffffffffffffffff},
     {0x6d18b887ea77c5de, 0xe0a303a9f1644f0b},
     {0xd5924a23e754b5fb, 0x7ff8000000000000},
     0x10},
    // faddp v0.2d,v1.2d,v2.2d
    {{0x6e62d420, 0xd503201f, 0xd503201f},
     0x02000000,
     {0x40fcb7cc3575dd88, 0x3d5690d37050c773},
     {0xfff0123456789abc, 0x4127def4dde5dcf2},
     {0x462d5c6c71faac61, 0xf88cb70ccf928f02},
     {0x40fcb7cc3575dd88, 0x7ff8000000000000},
     0x11},
    // fmulx s0,s1,s2
    {{0x5e22dc20, 0xd503201f, 0xd503201f},
     0x02000000,
     {0x7fc000017fc00001, 0x80000000c3c59c83},
     {0x6a72f634d28204b7, 0x33800000c5fc12c2},
     {0x46ebc42f4d2282ad, 0x44f8a8493f000000},
     {0x7fc00000, 0x0},
     0x0},
    // fmulx s0,s1,s2
    {{0x5e22dc20, 0xd503201f, 0xd503201f},
     0x02000000,
     {0x800fffffffffffff, 0x4291dff0af2312c1},
     {0x3fe0000000000000, 0x41efd2b2e1eda3a2},
     {0xbd5763302d5e1cad, 0x7ff8000000000001},
     {0x7fc00000, 0x0},
     0x0},
    // fmulx v0.2d,v1.2d,v2.2d
    {{0x4e62dc20, 0xd503201f, 0xd503201f},
     0x02000000,
     {0xd5924a23e754b5fb, 0x12},
     {0x6cdc562e94cfde2b, 0xffffffffffffffff},
     {0x6d18b887ea77c5de, 0xe0a303a9f1644f0b},
     {0xfff0000000000000, 0x7ff8000000000000},
     0x14},
    // fmulx v0.2d,v1.2d,v2.2d
    {{0x4e62dc20, 0xd503201f, 0xd503201f},
     0x02000000,
     {0x40fcb7cc3575dd88, 0x3d5690d37050c773},
     {0xfff0123456789abc, 0x4127def4dde5dcf2},
     {0x462d5c6c71faac61, 0xf88cb70ccf928f02},
     {0x7ff8000000000000, 0x3e90d551605bc4a1},
     0x11},
    // frecpx s0,s1
    {{0x5ea1f820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xa45f95d0ff812345, 0xfda779faa8881378},
     {0x8a5eacc11bff4725, 0x42e25bff0397d8b5},
     {0xbf8000004977870b, 0x78cbc5f2db63982a},
     {0xffc12345, 0x0},
     0x1},
    // frecpx s0,s1
    {{0x5ea1f820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xcf0000007f800001, 0x4fdd984f9c1b2102},
     {0x3fa8ee124f000000, 0x3ace0abb106f992e},
     {0x3f54d67951a160c0, 0xcb1bf633e91c4d46},
     {0x7fc00001, 0x0},
     0x1},
    // frecpx s0,s1
    {{0x5ea1f820, 0xd503201f, 0xd503201f},
     0x02000000,
     {0x7fc000017fc00001, 0x80000000c3c59c83},
     {0x6a72f634d28204b7, 0x33800000c5fc12c2},
     {0x46ebc42f4d2282ad, 0x44f8a8493f000000},
     {0x7fc00000, 0x0},
     0x0},
    // frecpx s0,s1
    {{0x5ea1f820, 0xd503201f, 0xd503201f},
     0x02000000,
     {0x800fffffffffffff, 0x4291dff0af2312c1},
     {0x3fe0000000000000, 0x41efd2b2e1eda3a2},
     {0xbd5763302d5e1cad, 0x7ff8000000000001},
     {0x7fc00000, 0x0},
     0x0},
    // frecpx d0,d1
    {{0x5ee1f820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0x7ff0000000000001, 0x40fe4ba71786db77},
     {0x45854547ac86b72c, 0x4330000000000001},
     {0xc65f7cbb0aade0f5, 0x41dab929e0c85aba},
     {0x7ff8000000000001, 0x0},
     0x1},
    // frecpx d0,d1
    {{0x5ee1f820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xfff0123456789abc, 0x7fefffffffffffff},
     {0xd3fac36157e67d78, 0xcbbfc2606706130},
     {0xc0ee23e83b648c7e, 0xbf6de68e12c0a1e2},
     {0xfff8123456789abc, 0x0},
     0x1},
    // frecpx d0,d1
    {{0x5ee1f820, 0xd503201f, 0xd503201f},
     0x02000000,
     {0x7ff0000000000001, 0x40fe4ba71786db77},
     {0x45854547ac86b72c, 0x4330000000000001},
     {0xc65f7cbb0aade0f5, 0x41dab929e0c85aba},
     {0x7ff8000000000000, 0x0},
     0x1},
    // frecpx d0,d1
    {{0x5ee1f820, 0xd503201f, 0xd503201f},
     0x02000000,
     {0xffffffffffffffff, 0xf726ebe356f6a75a},
     {0x834e7d0ee4765ab9, 0xeba68e2e3d460298},
     {0x7311df831c484a39, 0xe3},
     {0x7ff8000000000000, 0x0},
     0x0},
};

}  // namespace

TEST_F(Arm64FpVectorTest, NaN) {
  for (const FpVector& v : kNaN) Check(v);
}

}  // namespace berberis
