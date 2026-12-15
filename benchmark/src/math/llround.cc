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
#include "xtd/math/llround.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallLlround {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::llround(args...);
    }
  };

  struct CallLlroundf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::llroundf(args...);
    }
  };

}  // namespace

namespace math::llround {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<long long, float>("llround_i64_f32", CallLlround{}, n);
    benchmark::registerBenchmark<long long, double>("llround_i64_f64", CallLlround{}, n);
    benchmark::registerBenchmark<long long, int>("llround_i64_i32", CallLlround{}, n);
    benchmark::registerBenchmark<float, float>("llroundf_f32", CallLlroundf{}, n);
    benchmark::registerBenchmark<float, double>("llroundf_f32_f64", CallLlroundf{}, n);
    benchmark::registerBenchmark<float, int>("llroundf_f32_i32", CallLlroundf{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<float>("llround_f32", CallLlround{});
    benchmark::registerLatencyBenchmark<double>("llround_f64", CallLlround{});
  }

}  // namespace math::llround
