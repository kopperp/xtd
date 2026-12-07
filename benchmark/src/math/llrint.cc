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
#include "xtd/math/llrint.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallLlrint {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::llrint(args...);
    }
  };

  struct CallLlrintf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::llrintf(args...);
    }
  };

}  // namespace

namespace math::llrint {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<long long, float>("llrint_i64_f32", CallLlrint{}, n);
    benchmark::registerBenchmark<long long, double>("llrint_i64_f64", CallLlrint{}, n);
    benchmark::registerBenchmark<long long, int>("llrint_i64_i32", CallLlrint{}, n);
    benchmark::registerBenchmark<float, float>("llrintf_f32", CallLlrintf{}, n);
    benchmark::registerBenchmark<float, double>("llrintf_f32_f64", CallLlrintf{}, n);
    benchmark::registerBenchmark<float, int>("llrintf_f32_i32", CallLlrintf{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<float>("llrint_f32", CallLlrint{});
    benchmark::registerLatencyBenchmark<double>("llrint_f64", CallLlrint{});
  }

}  // namespace math::llrint
