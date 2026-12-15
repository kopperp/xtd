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
#include "xtd/math/fabs.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallFabs {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fabs(args...);
    }
  };

  struct CallFabsf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fabsf(args...);
    }
  };

  struct CallFabsf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fabsf16(args...);
    }
  };

}  // namespace

namespace math::fabs {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("fabs_f16", CallFabs{}, n);
    benchmark::registerBenchmark<float, float>("fabs_f32", CallFabs{}, n);
    benchmark::registerBenchmark<double, double>("fabs_f64", CallFabs{}, n);
    benchmark::registerBenchmark<double, int>("fabs_f64_i32", CallFabs{}, n);
    benchmark::registerBenchmark<float, double>("fabsf_f32_f64", CallFabsf{}, n);
    benchmark::registerBenchmark<float, int>("fabsf_f32_i32", CallFabsf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("fabsf16_f16_f32", CallFabsf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("fabsf16_f16_f64", CallFabsf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("fabs_f16", CallFabs{});
    benchmark::registerLatencyBenchmark<float>("fabs_f32", CallFabs{});
    benchmark::registerLatencyBenchmark<double>("fabs_f64", CallFabs{});
  }

}  // namespace math::fabs
