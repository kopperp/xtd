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
#include "xtd/math/asinh.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallAsinh {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::asinh(args...);
    }
  };

  struct CallAsinhf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::asinhf(args...);
    }
  };

  struct CallAsinhf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::asinhf16(args...);
    }
  };

}  // namespace

namespace math::asinh {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("asinh_f16", CallAsinh{}, n);
    benchmark::registerBenchmark<float, float>("asinh_f32", CallAsinh{}, n);
    benchmark::registerBenchmark<double, double>("asinh_f64", CallAsinh{}, n);
    benchmark::registerBenchmark<double, int>("asinh_f64_i32", CallAsinh{}, n);
    benchmark::registerBenchmark<float, double>("asinhf_f32_f64", CallAsinhf{}, n);
    benchmark::registerBenchmark<float, int>("asinhf_f32_i32", CallAsinhf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("asinhf16_f16_f32", CallAsinhf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("asinhf16_f16_f64", CallAsinhf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("asinh_f16", CallAsinh{});
    benchmark::registerLatencyBenchmark<float>("asinh_f32", CallAsinh{});
    benchmark::registerLatencyBenchmark<double>("asinh_f64", CallAsinh{});
  }

}  // namespace math::asinh
