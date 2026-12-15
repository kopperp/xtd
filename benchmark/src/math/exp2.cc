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
#include "xtd/math/exp2.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallExp2 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::exp2(args...);
    }
  };

  struct CallExp2f {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::exp2f(args...);
    }
  };

  struct CallExp2f16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::exp2f16(args...);
    }
  };

}  // namespace

namespace math::exp2 {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("exp2_f16", CallExp2{}, n);
    benchmark::registerBenchmark<float, float>("exp2_f32", CallExp2{}, n);
    benchmark::registerBenchmark<double, double>("exp2_f64", CallExp2{}, n);
    benchmark::registerBenchmark<double, int>("exp2_f64_i32", CallExp2{}, n);
    benchmark::registerBenchmark<float, double>("exp2f_f32_f64", CallExp2f{}, n);
    benchmark::registerBenchmark<float, int>("exp2f_f32_i32", CallExp2f{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("exp2f16_f16_f32", CallExp2f16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("exp2f16_f16_f64", CallExp2f16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("exp2_f16", CallExp2{});
    benchmark::registerLatencyBenchmark<float>("exp2_f32", CallExp2{});
    benchmark::registerLatencyBenchmark<double>("exp2_f64", CallExp2{});
  }

}  // namespace math::exp2
