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
#include "xtd/math/signbit.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallSignbit {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::signbit(args...);
    }
  };

}  // namespace

namespace math::signbit {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<int, float>("signbit_i32_f32", CallSignbit{}, n);
    benchmark::registerBenchmark<int, double>("signbit_i32_f64", CallSignbit{}, n);
    benchmark::registerBenchmark<int, int>("signbit_i32_i32", CallSignbit{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<float>("signbit_f32", CallSignbit{});
    benchmark::registerLatencyBenchmark<double>("signbit_f64", CallSignbit{});
  }

}  // namespace math::signbit
