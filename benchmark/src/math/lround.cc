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
#include "xtd/math/lround.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallLround {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::lround(args...);
    }
  };

  struct CallLroundf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::lroundf(args...);
    }
  };

}  // namespace

namespace math::lround {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<long, float>("lround_i64_f32", CallLround{}, n);
    benchmark::registerBenchmark<long, double>("lround_i64_f64", CallLround{}, n);
    benchmark::registerBenchmark<long, int>("lround_i64_i32", CallLround{}, n);
    benchmark::registerBenchmark<float, float>("lroundf_f32", CallLroundf{}, n);
    benchmark::registerBenchmark<float, double>("lroundf_f32_f64", CallLroundf{}, n);
    benchmark::registerBenchmark<float, int>("lroundf_f32_i32", CallLroundf{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<float>("lround_f32", CallLround{});
    benchmark::registerLatencyBenchmark<double>("lround_f64", CallLround{});
  }

}  // namespace math::lround
