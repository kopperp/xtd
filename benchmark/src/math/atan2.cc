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
#include "xtd/math/atan2.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallAtan2 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::atan2(args...);
    }
  };

  struct CallAtan2f {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::atan2f(args...);
    }
  };

}  // namespace

namespace math::atan2 {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<float, float, float>("atan2_f32_f32_f32", CallAtan2{}, n);
    benchmark::registerBenchmark<double, double, double>("atan2_f64_f64_f64", CallAtan2{}, n);
    benchmark::registerBenchmark<double, float, float>("atan2_f64_f32_f32", CallAtan2{}, n);
    benchmark::registerBenchmark<float, double, double>("atan2f_f32_f64_f64", CallAtan2f{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<double>("atan2_f64", CallAtan2{}, 1.0);
    benchmark::registerLatencyBenchmark<float>("atan2_f32", CallAtan2f{}, 1.0f);
  }

}  // namespace math::atan2
