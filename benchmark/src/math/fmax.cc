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
#include "xtd/math/fmax.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallFmax {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fmax(args...);
    }
  };

  struct CallFmaxf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fmaxf(args...);
    }
  };

  struct CallFmaxf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fmaxf16(args...);
    }
  };

}  // namespace

namespace math::fmax {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t, xtd::float16_t>("fmax_f16_f16_f16", CallFmax{}, n);
    benchmark::registerBenchmark<float, float, float>("fmax_f32_f32_f32", CallFmax{}, n);
    benchmark::registerBenchmark<double, double, double>("fmax_f64_f64_f64", CallFmax{}, n);
    benchmark::registerBenchmark<double, float, float>("fmax_f64_f32_f32", CallFmax{}, n);
    benchmark::registerBenchmark<float, double, double>("fmaxf_f32_f64_f64", CallFmaxf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float, float>("fmaxf16_f16_f32_f32", CallFmaxf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double, double>("fmaxf16_f16_f64_f64", CallFmaxf16{}, n);
  }

}  // namespace math::fmax
