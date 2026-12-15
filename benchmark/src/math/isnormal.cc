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
#include "xtd/math/isnormal.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallIsnormal {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::isnormal(args...);
    }
  };

}  // namespace

namespace math::isnormal {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<int, xtd::float16_t>("isnormal_i32_f16", CallIsnormal{}, n);
    benchmark::registerBenchmark<int, float>("isnormal_i32_f32", CallIsnormal{}, n);
    benchmark::registerBenchmark<int, double>("isnormal_i32_f64", CallIsnormal{}, n);
    benchmark::registerBenchmark<int, int>("isnormal_i32_i32", CallIsnormal{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("isnormal_f16", CallIsnormal{});
    benchmark::registerLatencyBenchmark<float>("isnormal_f32", CallIsnormal{});
    benchmark::registerLatencyBenchmark<double>("isnormal_f64", CallIsnormal{});
  }

}  // namespace math::isnormal
