/*
 * Copyright 2026 European Organization for Nuclear Research (CERN)
 * Authors: Patrick Kopper <patrick.kopper@cern.ch>
 * SPDX-License-Identifier: MPL-2.0
 */

// C++ standard headers
#include <cstddef>

// alpaka headers
#include <alpaka/alpaka.hpp>

// xtd headers
#include "xtd/math/round.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallRound {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::round(args...);
    }
  };

  struct CallRoundf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::roundf(args...);
    }
  };

  struct CallRoundf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::roundf16(args...);
    }
  };

}  // namespace

namespace math::round {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("round_f16", CallRound{}, n);
    benchmark::registerBenchmark<float, float>("round_f32", CallRound{}, n);
    benchmark::registerBenchmark<double, double>("round_f64", CallRound{}, n);
    benchmark::registerBenchmark<double, int>("round_f64_i32", CallRound{}, n);
    benchmark::registerBenchmark<float, double>("roundf_f32_f64", CallRoundf{}, n);
    benchmark::registerBenchmark<float, int>("roundf_f32_i32", CallRoundf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("roundf16_f16_f32", CallRoundf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("roundf16_f16_f64", CallRoundf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("round_f16", CallRound{});
    benchmark::registerLatencyBenchmark<float>("round_f32", CallRound{});
    benchmark::registerLatencyBenchmark<double>("round_f64", CallRound{});
  }

}  // namespace math::round
