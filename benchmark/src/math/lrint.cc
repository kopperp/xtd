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
#include "xtd/math/lrint.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallLrint {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::lrint(args...);
    }
  };

  struct CallLrintf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::lrintf(args...);
    }
  };

}  // namespace

namespace math::lrint {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<long, float>("lrint_i64_f32", CallLrint{}, n);
    benchmark::registerBenchmark<long, double>("lrint_i64_f64", CallLrint{}, n);
    benchmark::registerBenchmark<long, int>("lrint_i64_i32", CallLrint{}, n);
    benchmark::registerBenchmark<float, float>("lrintf_f32", CallLrintf{}, n);
    benchmark::registerBenchmark<float, double>("lrintf_f32_f64", CallLrintf{}, n);
    benchmark::registerBenchmark<float, int>("lrintf_f32_i32", CallLrintf{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<float>("lrint_f32", CallLrint{});
    benchmark::registerLatencyBenchmark<double>("lrint_f64", CallLrint{});
  }

}  // namespace math::lrint
