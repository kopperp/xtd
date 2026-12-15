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
#include "xtd/math/expm1.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallExpm1 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::expm1(args...);
    }
  };

  struct CallExpm1f {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::expm1f(args...);
    }
  };

  struct CallExpm1f16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::expm1f16(args...);
    }
  };

}  // namespace

namespace math::expm1 {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("expm1_f16", CallExpm1{}, n);
    benchmark::registerBenchmark<float, float>("expm1_f32", CallExpm1{}, n);
    benchmark::registerBenchmark<double, double>("expm1_f64", CallExpm1{}, n);
    benchmark::registerBenchmark<double, int>("expm1_f64_i32", CallExpm1{}, n);
    benchmark::registerBenchmark<float, double>("expm1f_f32_f64", CallExpm1f{}, n);
    benchmark::registerBenchmark<float, int>("expm1f_f32_i32", CallExpm1f{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("expm1f16_f16_f32", CallExpm1f16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("expm1f16_f16_f64", CallExpm1f16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("expm1_f16", CallExpm1{});
    benchmark::registerLatencyBenchmark<float>("expm1_f32", CallExpm1{});
    benchmark::registerLatencyBenchmark<double>("expm1_f64", CallExpm1{});
  }

}  // namespace math::expm1
