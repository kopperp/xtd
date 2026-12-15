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
#include "xtd/math/cos.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallCos {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::cos(args...);
    }
  };

  struct CallCosf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::cosf(args...);
    }
  };

  struct CallCosf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::cosf16(args...);
    }
  };

}  // namespace

namespace math::cos {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("cos_f16", CallCos{}, n);
    benchmark::registerBenchmark<float, float>("cos_f32", CallCos{}, n);
    benchmark::registerBenchmark<double, double>("cos_f64", CallCos{}, n);
    benchmark::registerBenchmark<double, int>("cos_f64_i32", CallCos{}, n);
    benchmark::registerBenchmark<float, double>("cosf_f32_f64", CallCosf{}, n);
    benchmark::registerBenchmark<float, int>("cosf_f32_i32", CallCosf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("cosf16_f16_f32", CallCosf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("cosf16_f16_f64", CallCosf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("cos_f16", CallCos{});
    benchmark::registerLatencyBenchmark<float>("cos_f32", CallCos{});
    benchmark::registerLatencyBenchmark<double>("cos_f64", CallCos{});
  }

}  // namespace math::cos
