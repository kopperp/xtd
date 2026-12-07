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
#include "xtd/math/fpclassify.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallFpclassify {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fpclassify(args...);
    }
  };

}  // namespace

namespace math::fpclassify {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<int, xtd::float16_t>("fpclassify_i32_f16", CallFpclassify{}, n);
    benchmark::registerBenchmark<int, float>("fpclassify_i32_f32", CallFpclassify{}, n);
    benchmark::registerBenchmark<int, double>("fpclassify_i32_f64", CallFpclassify{}, n);
    benchmark::registerBenchmark<int, int>("fpclassify_i32_i32", CallFpclassify{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("fpclassify_f16", CallFpclassify{});
    benchmark::registerLatencyBenchmark<float>("fpclassify_f32", CallFpclassify{});
    benchmark::registerLatencyBenchmark<double>("fpclassify_f64", CallFpclassify{});
  }

}  // namespace math::fpclassify
