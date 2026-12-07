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
#include "xtd/math/exp.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallExp {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::exp(args...);
    }
  };

  struct CallExpf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::expf(args...);
    }
  };

  struct CallExpf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::expf16(args...);
    }
  };

}  // namespace

namespace math::exp {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("exp_f16", CallExp{}, n);
    benchmark::registerBenchmark<float, float>("exp_f32", CallExp{}, n);
    benchmark::registerBenchmark<double, double>("exp_f64", CallExp{}, n);
    benchmark::registerBenchmark<double, int>("exp_f64_i32", CallExp{}, n);
    benchmark::registerBenchmark<float, double>("expf_f32_f64", CallExpf{}, n);
    benchmark::registerBenchmark<float, int>("expf_f32_i32", CallExpf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("expf16_f16_f32", CallExpf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("expf16_f16_f64", CallExpf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("exp_f16", CallExp{});
    benchmark::registerLatencyBenchmark<float>("exp_f32", CallExp{});
    benchmark::registerLatencyBenchmark<double>("exp_f64", CallExp{});
  }

}  // namespace math::exp
