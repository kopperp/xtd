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
#include "xtd/math/sin.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallSin {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::sin(args...);
    }
  };

  struct CallSinf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::sinf(args...);
    }
  };

  struct CallSinf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::sinf16(args...);
    }
  };

}  // namespace

namespace math::sin {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("sin_f16", CallSin{}, n);
    benchmark::registerBenchmark<float, float>("sin_f32", CallSin{}, n);
    benchmark::registerBenchmark<double, double>("sin_f64", CallSin{}, n);
    benchmark::registerBenchmark<double, int>("sin_f64_i32", CallSin{}, n);
    benchmark::registerBenchmark<float, double>("sinf_f32_f64", CallSinf{}, n);
    benchmark::registerBenchmark<float, int>("sinf_f32_i32", CallSinf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("sinf16_f16_f32", CallSinf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("sinf16_f16_f64", CallSinf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("sin_f16", CallSin{});
    benchmark::registerLatencyBenchmark<float>("sin_f32", CallSin{});
    benchmark::registerLatencyBenchmark<double>("sin_f64", CallSin{});
  }

}  // namespace math::sin
