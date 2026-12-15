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
#include "xtd/math/tan.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallTan {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::tan(args...);
    }
  };

  struct CallTanf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::tanf(args...);
    }
  };

  struct CallTanf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::tanf16(args...);
    }
  };

}  // namespace

namespace math::tan {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("tan_f16", CallTan{}, n);
    benchmark::registerBenchmark<float, float>("tan_f32", CallTan{}, n);
    benchmark::registerBenchmark<double, double>("tan_f64", CallTan{}, n);
    benchmark::registerBenchmark<double, int>("tan_f64_i32", CallTan{}, n);
    benchmark::registerBenchmark<float, double>("tanf_f32_f64", CallTanf{}, n);
    benchmark::registerBenchmark<float, int>("tanf_f32_i32", CallTanf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("tanf16_f16_f32", CallTanf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("tanf16_f16_f64", CallTanf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("tan_f16", CallTan{});
    benchmark::registerLatencyBenchmark<float>("tan_f32", CallTan{});
    benchmark::registerLatencyBenchmark<double>("tan_f64", CallTan{});
  }

}  // namespace math::tan
