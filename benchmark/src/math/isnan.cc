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
#include "xtd/math/isnan.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallIsnan {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::isnan(args...);
    }
  };

}  // namespace

namespace math::isnan {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<int, xtd::float16_t>("isnan_i32_f16", CallIsnan{}, n);
    benchmark::registerBenchmark<int, float>("isnan_i32_f32", CallIsnan{}, n);
    benchmark::registerBenchmark<int, double>("isnan_i32_f64", CallIsnan{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("isnan_f16", CallIsnan{});
    benchmark::registerLatencyBenchmark<float>("isnan_f32", CallIsnan{});
    benchmark::registerLatencyBenchmark<double>("isnan_f64", CallIsnan{});
  }

}  // namespace math::isnan
