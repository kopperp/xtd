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
#include "xtd/math/tanh.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallTanh {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::tanh(args...);
    }
  };

  struct CallTanhf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::tanhf(args...);
    }
  };

  struct CallTanhf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::tanhf16(args...);
    }
  };

}  // namespace

namespace math::tanh {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("tanh_f16", CallTanh{}, n);
    benchmark::registerBenchmark<float, float>("tanh_f32", CallTanh{}, n);
    benchmark::registerBenchmark<double, double>("tanh_f64", CallTanh{}, n);
    benchmark::registerBenchmark<double, int>("tanh_f64_i32", CallTanh{}, n);
    benchmark::registerBenchmark<float, double>("tanhf_f32_f64", CallTanhf{}, n);
    benchmark::registerBenchmark<float, int>("tanhf_f32_i32", CallTanhf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("tanhf16_f16_f32", CallTanhf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("tanhf16_f16_f64", CallTanhf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("tanh_f16", CallTanh{});
    benchmark::registerLatencyBenchmark<float>("tanh_f32", CallTanh{});
    benchmark::registerLatencyBenchmark<double>("tanh_f64", CallTanh{});
  }

}  // namespace math::tanh
