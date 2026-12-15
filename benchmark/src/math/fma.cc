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
#include "xtd/math/fma.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallFma {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fma(args...);
    }
  };

  struct CallFmaf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fmaf(args...);
    }
  };

  struct CallFmaf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fmaf16(args...);
    }
  };

}  // namespace

namespace math::fma {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t, xtd::float16_t, xtd::float16_t>("fma_f16_f16_f16_f16", CallFma{}, n);
    benchmark::registerBenchmark<float, float, float, float>("fma_f32_f32_f32_f32", CallFma{}, n);
    benchmark::registerBenchmark<double, double, double, double>("fma_f64_f64_f64_f64", CallFma{}, n);
    benchmark::registerBenchmark<double, float, float, float>("fma_f64_f32_f32_f32", CallFma{}, n);
    benchmark::registerBenchmark<float, double, double, double>("fmaf_f32_f64_f64_f64", CallFmaf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float, float, float>("fmaf16_f16_f32_f32_f32", CallFmaf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double, double, double>("fmaf16_f16_f64_f64_f64", CallFmaf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<double>("fma_f64", CallFma{}, 0.5, 0.25);
    benchmark::registerLatencyBenchmark<float>("fma_f32", CallFmaf{}, 0.5, 0.25);
  }

}  // namespace math::fma
