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
#include "xtd/math/nearbyint.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallNearbyint {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::nearbyint(args...);
    }
  };

  struct CallNearbyintf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::nearbyintf(args...);
    }
  };

}  // namespace

namespace math::nearbyint {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<float, float>("nearbyint_f32", CallNearbyint{}, n);
    benchmark::registerBenchmark<double, double>("nearbyint_f64", CallNearbyint{}, n);
    benchmark::registerBenchmark<double, int>("nearbyint_f64_i32", CallNearbyint{}, n);
    benchmark::registerBenchmark<float, double>("nearbyintf_f32_f64", CallNearbyintf{}, n);
    benchmark::registerBenchmark<float, int>("nearbyintf_f32_i32", CallNearbyintf{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<float>("nearbyint_f32", CallNearbyint{});
    benchmark::registerLatencyBenchmark<double>("nearbyint_f64", CallNearbyint{});
  }

}  // namespace math::nearbyint
