/*
 * Copyright 2026 European Organization for Nuclear Research (CERN)
 * Authors: Patrick Kopper <patrick.kopper@cern.ch>
 * SPDX-License-Identifier: MPL-2.0
 */

#pragma once

// C++ standard headers
#include <cstddef>
#include <cstdint>
#include <type_traits>

// alpaka headers
#include <alpaka/alpaka.hpp>

namespace benchmark {

  // Input values per input type
  constexpr std::size_t kSharedInputCount = 1024;

  ALPAKA_FN_HOST_ACC inline std::uint32_t hashIndex(std::uint32_t input, std::uint32_t index) {
    std::uint32_t x = index * 0x9E3779B9u + input * 0x85EBCA6Bu + 0x6A09E667u;
    x ^= x >> 16u;
    x *= 0x7FEB352Du;
    x ^= x >> 15u;
    x *= 0x846CA68Bu;
    x ^= x >> 16u;
    return x;
  }

  // Input value j for input number `input`, in [lo, lo + span), converted to T.
  // Integers up to 2^24 are exact in float.
  template <typename T>
  ALPAKA_FN_HOST_ACC inline T inputValue(std::size_t j, std::uint32_t input, std::int32_t lo, std::int32_t span) {
    std::int32_t v = 0;
    if (j == 0) {
      v = lo;
    } else if (j == 1) {
      v = lo + span - 1;
    } else if (j == 2) {
      v = 0;
    } else {
      auto const h = hashIndex(input, static_cast<std::uint32_t>(j));
      v = lo + static_cast<std::int32_t>(h % static_cast<std::uint32_t>(span));
    }
    if constexpr (std::is_integral_v<T>) {
      return static_cast<T>(v);
    } else {
      return static_cast<T>(static_cast<float>(v));
    }
  }

  // Input range of the benchmarks: integers, uniform in [lo, hi). Operations
  // without kInputRange member accept any real input
  struct InputRange {
    std::int32_t lo;  // inclusive
    std::int32_t hi;  // exclusive
  };

  // Covers the float16 finite range, -65504 to 65504 (inclusive)
  inline constexpr InputRange kDefaultInputRange{.lo=-65504, .hi=65505};

  template <typename T_Op>
  constexpr InputRange inputRangeOf() {
    if constexpr (requires { T_Op::kInputRange; }) {
      return T_Op::kInputRange;
    } else {
      return kDefaultInputRange;
    }
  }

}  // namespace benchmark
