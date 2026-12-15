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
#include "xtd/math/cbrt.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallCbrt {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::cbrt(args...);
    }
  };

  struct CallCbrtf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::cbrtf(args...);
    }
  };

  struct CallCbrtf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::cbrtf16(args...);
    }
  };

}  // namespace

namespace math::cbrt {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("cbrt_f16", CallCbrt{}, n);
    benchmark::registerBenchmark<float, float>("cbrt_f32", CallCbrt{}, n);
    benchmark::registerBenchmark<double, double>("cbrt_f64", CallCbrt{}, n);
    benchmark::registerBenchmark<double, int>("cbrt_f64_i32", CallCbrt{}, n);
    benchmark::registerBenchmark<float, double>("cbrtf_f32_f64", CallCbrtf{}, n);
    benchmark::registerBenchmark<float, int>("cbrtf_f32_i32", CallCbrtf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("cbrtf16_f16_f32", CallCbrtf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("cbrtf16_f16_f64", CallCbrtf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("cbrt_f16", CallCbrt{});
    benchmark::registerLatencyBenchmark<float>("cbrt_f32", CallCbrt{});
    benchmark::registerLatencyBenchmark<double>("cbrt_f64", CallCbrt{});
  }

}  // namespace math::cbrt
