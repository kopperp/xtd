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
#include "xtd/math/fmin.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallFmin {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fmin(args...);
    }
  };

  struct CallFminf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fminf(args...);
    }
  };

  struct CallFminf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fminf16(args...);
    }
  };

}  // namespace

namespace math::fmin {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t, xtd::float16_t>("fmin_f16_f16_f16", CallFmin{}, n);
    benchmark::registerBenchmark<float, float, float>("fmin_f32_f32_f32", CallFmin{}, n);
    benchmark::registerBenchmark<double, double, double>("fmin_f64_f64_f64", CallFmin{}, n);
    benchmark::registerBenchmark<double, float, float>("fmin_f64_f32_f32", CallFmin{}, n);
    benchmark::registerBenchmark<float, double, double>("fminf_f32_f64_f64", CallFminf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float, float>("fminf16_f16_f32_f32", CallFminf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double, double>("fminf16_f16_f64_f64", CallFminf16{}, n);
  }

}  // namespace math::fmin
