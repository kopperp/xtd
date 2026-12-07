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
#include "xtd/math/atan.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallAtan {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::atan(args...);
    }
  };

  struct CallAtanf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::atanf(args...);
    }
  };

  struct CallAtanf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::atanf16(args...);
    }
  };

}  // namespace

namespace math::atan {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("atan_f16", CallAtan{}, n);
    benchmark::registerBenchmark<float, float>("atan_f32", CallAtan{}, n);
    benchmark::registerBenchmark<double, double>("atan_f64", CallAtan{}, n);
    benchmark::registerBenchmark<double, int>("atan_f64_i32", CallAtan{}, n);
    benchmark::registerBenchmark<float, double>("atanf_f32_f64", CallAtanf{}, n);
    benchmark::registerBenchmark<float, int>("atanf_f32_i32", CallAtanf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("atanf16_f16_f32", CallAtanf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("atanf16_f16_f64", CallAtanf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("atan_f16", CallAtan{});
    benchmark::registerLatencyBenchmark<float>("atan_f32", CallAtan{});
    benchmark::registerLatencyBenchmark<double>("atan_f64", CallAtan{});
  }

}  // namespace math::atan
