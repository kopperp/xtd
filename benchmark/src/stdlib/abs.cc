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
#include "xtd/stdlib/abs.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallAbs {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::abs(args...);
    }
  };

}  // namespace

namespace stdlib::abs {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<int, int>("abs_i32_i32", CallAbs{}, n);
    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("abs_f16", CallAbs{}, n);
    benchmark::registerBenchmark<float, float>("abs_f32", CallAbs{}, n);
    benchmark::registerBenchmark<double, double>("abs_f64", CallAbs{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("abs_f16", CallAbs{});
    benchmark::registerLatencyBenchmark<float>("abs_f32", CallAbs{});
    benchmark::registerLatencyBenchmark<double>("abs_f64", CallAbs{});
  }

}  // namespace stdlib::abs
