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

// Results of Arm for the rounding mode and the exception flags reach the guest.
// The operands are those of a random comparison with qemu (Cortex-A76) that differed before.

#include "fp_vectors_test.h"

namespace berberis {

namespace {

constexpr FpVector kFlags[] = {
    // fsqrt s0,s1
    {{0x1e21c020, 0xd503201f, 0xd503201f},
     0x00000000,
     {0x78ceb6a99335ea0b, 0xc09dbd593e5f2709},
     {0x41772459f2445d86, 0x7bb8f659db2feb43},
     {0x4330000000000001, 0xc15011f4e147cf70},
     {0x7fc00000, 0x0},
     0x1},
    // fsqrt s0,s1
    {{0x1e21c020, 0xd503201f, 0xd503201f},
     0x00400000,
     {0x78ceb6a99335ea0b, 0xc09dbd593e5f2709},
     {0x41772459f2445d86, 0x7bb8f659db2feb43},
     {0x4330000000000001, 0xc15011f4e147cf70},
     {0x7fc00000, 0x0},
     0x1},
    // fsqrt s0,s1
    {{0x1e21c020, 0xd503201f, 0xd503201f},
     0x00800000,
     {0x78ceb6a99335ea0b, 0xc09dbd593e5f2709},
     {0x41772459f2445d86, 0x7bb8f659db2feb43},
     {0x4330000000000001, 0xc15011f4e147cf70},
     {0x7fc00000, 0x0},
     0x1},
    // fsqrt s0,s1
    {{0x1e21c020, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0x78ceb6a99335ea0b, 0xc09dbd593e5f2709},
     {0x41772459f2445d86, 0x7bb8f659db2feb43},
     {0x4330000000000001, 0xc15011f4e147cf70},
     {0x7fc00000, 0x0},
     0x1},
    // fsqrt d0,d1
    {{0x1e61c020, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x7ff8000000000000, 0x0},
     0x1},
    // fsqrt d0,d1
    {{0x1e61c020, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x7ff8000000000000, 0x0},
     0x1},
    // fsqrt d0,d1
    {{0x1e61c020, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x7ff8000000000000, 0x0},
     0x1},
    // fsqrt d0,d1
    {{0x1e61c020, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xe79eb6f47f800000, 0xba2a4eefff812345},
     {0x3f0548dc5e16851d, 0x180ccf2ec40ac4ac},
     {0x3ab8f9dc943b8a08, 0x807fffff3a36cac5},
     {0x7ff8000000000000, 0x0},
     0x1},
    // fcmgt v0.2s,v1.2s,v2.2s
    {{0x2ea2e420, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xbfa69d5b56a1cc45, 0xb9cf4c1a76f6a433},
     {0x7ff0000000000000, 0x896a97c9ec9e202f},
     {0xb9a215b7dadc127b, 0x2be6aebccf0331e1},
     {0xffffffff, 0x0},
     0x1},
    // fcmgt v0.2s,v1.2s,v2.2s
    {{0x2ea2e420, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xbfa69d5b56a1cc45, 0xb9cf4c1a76f6a433},
     {0x7ff0000000000000, 0x896a97c9ec9e202f},
     {0xb9a215b7dadc127b, 0x2be6aebccf0331e1},
     {0xffffffff, 0x0},
     0x1},
    // fcmgt v0.2s,v1.2s,v2.2s
    {{0x2ea2e420, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xbfa69d5b56a1cc45, 0xb9cf4c1a76f6a433},
     {0x7ff0000000000000, 0x896a97c9ec9e202f},
     {0xb9a215b7dadc127b, 0x2be6aebccf0331e1},
     {0xffffffff, 0x0},
     0x1},
    // fcmgt v0.2s,v1.2s,v2.2s
    {{0x2ea2e420, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xbfa69d5b56a1cc45, 0xb9cf4c1a76f6a433},
     {0x7ff0000000000000, 0x896a97c9ec9e202f},
     {0xb9a215b7dadc127b, 0x2be6aebccf0331e1},
     {0xffffffff, 0x0},
     0x1},
    // fcmge v0.2d,v1.2d,v2.2d
    {{0x6e62e420, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xd5924a23e754b5fb, 0x12},
     {0x6cdc562e94cfde2b, 0xffffffffffffffff},
     {0x6d18b887ea77c5de, 0xe0a303a9f1644f0b},
     {0x0, 0x0},
     0x1},
    // fcmge v0.2d,v1.2d,v2.2d
    {{0x6e62e420, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xd5924a23e754b5fb, 0x12},
     {0x6cdc562e94cfde2b, 0xffffffffffffffff},
     {0x6d18b887ea77c5de, 0xe0a303a9f1644f0b},
     {0x0, 0x0},
     0x1},
    // fcmge v0.2d,v1.2d,v2.2d
    {{0x6e62e420, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xd5924a23e754b5fb, 0x12},
     {0x6cdc562e94cfde2b, 0xffffffffffffffff},
     {0x6d18b887ea77c5de, 0xe0a303a9f1644f0b},
     {0x0, 0x0},
     0x1},
    // fcmge v0.2d,v1.2d,v2.2d
    {{0x6e62e420, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xd5924a23e754b5fb, 0x12},
     {0x6cdc562e94cfde2b, 0xffffffffffffffff},
     {0x6d18b887ea77c5de, 0xe0a303a9f1644f0b},
     {0x0, 0x0},
     0x1},
    // facgt v0.4s,v1.4s,v2.4s
    {{0x6ea2ec20, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xbfa69d5b56a1cc45, 0xb9cf4c1a76f6a433},
     {0x7ff0000000000000, 0x896a97c9ec9e202f},
     {0xb9a215b7dadc127b, 0x2be6aebccf0331e1},
     {0xffffffff, 0xffffffffffffffff},
     0x1},
    // facgt v0.4s,v1.4s,v2.4s
    {{0x6ea2ec20, 0xd503201f, 0xd503201f},
     0x00400000,
     {0xbfa69d5b56a1cc45, 0xb9cf4c1a76f6a433},
     {0x7ff0000000000000, 0x896a97c9ec9e202f},
     {0xb9a215b7dadc127b, 0x2be6aebccf0331e1},
     {0xffffffff, 0xffffffffffffffff},
     0x1},
    // facgt v0.4s,v1.4s,v2.4s
    {{0x6ea2ec20, 0xd503201f, 0xd503201f},
     0x00800000,
     {0xbfa69d5b56a1cc45, 0xb9cf4c1a76f6a433},
     {0x7ff0000000000000, 0x896a97c9ec9e202f},
     {0xb9a215b7dadc127b, 0x2be6aebccf0331e1},
     {0xffffffff, 0xffffffffffffffff},
     0x1},
    // facgt v0.4s,v1.4s,v2.4s
    {{0x6ea2ec20, 0xd503201f, 0xd503201f},
     0x00c00000,
     {0xbfa69d5b56a1cc45, 0xb9cf4c1a76f6a433},
     {0x7ff0000000000000, 0x896a97c9ec9e202f},
     {0xb9a215b7dadc127b, 0x2be6aebccf0331e1},
     {0xffffffff, 0xffffffffffffffff},
     0x1},
    // fcmpe s1,s2; mrs x9,nzcv; fmov d0,x9
    {{0x1e222030, 0xd53b4209, 0x9e670120},
     0x00000000,
     {0x7fc000017fc00001, 0x80000000c3c59c83},
     {0x6a72f634d28204b7, 0x33800000c5fc12c2},
     {0x46ebc42f4d2282ad, 0x44f8a8493f000000},
     {0x30000000, 0x0},
     0x1},
    // fcmpe d1,#0.0; mrs x9,nzcv; fmov d0,x9
    {{0x1e602038, 0xd53b4209, 0x9e670120},
     0x00000000,
     {0xffffffffffffffff, 0xf726ebe356f6a75a},
     {0x834e7d0ee4765ab9, 0xeba68e2e3d460298},
     {0x7311df831c484a39, 0xe3},
     {0x30000000, 0x0},
     0x1},
    // fmov x9,d1; ucvtf d0,x9
    {{0x9e660029, 0x9e630120, 0xd503201f},
     0x00800000,
     {0x0, 0xdaf7a012efd5d4e6},
     {0xbdaec78d2baffe34, 0x2fb3cbc07e72912f},
     {0xc4, 0xd797edd91b0f5c2},
     {0x0, 0x0},
     0x0},
    // ucvtf v0.2d,v1.2d
    {{0x6e61d820, 0xd503201f, 0xd503201f},
     0x00800000,
     {0x0, 0xdaf7a012efd5d4e6},
     {0xbdaec78d2baffe34, 0x2fb3cbc07e72912f},
     {0xc4, 0xd797edd91b0f5c2},
     {0x0, 0x43eb5ef4025dfaba},
     0x10},
    // fcmlt v0.2d,v1.2d,#0.0
    {{0x4ee0e820, 0xd503201f, 0xd503201f},
     0x00000000,
     {0xffffffffffffffff, 0xf726ebe356f6a75a},
     {0x834e7d0ee4765ab9, 0xeba68e2e3d460298},
     {0x7311df831c484a39, 0xe3},
     {0x0, 0xffffffffffffffff},
     0x1},
};

}  // namespace

TEST_F(Arm64FpVectorTest, Flags) {
  for (const FpVector& v : kFlags) Check(v);
}

}  // namespace berberis
