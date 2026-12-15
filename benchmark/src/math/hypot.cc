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
#include "xtd/math/hypot.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallHypot {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::hypot(args...);
    }
  };

  struct CallHypotf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::hypotf(args...);
    }
  };

}  // namespace

namespace math::hypot {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<float, float, float>("hypot_f32_f32_f32", CallHypot{}, n);
    benchmark::registerBenchmark<double, double, double>("hypot_f64_f64_f64", CallHypot{}, n);
    benchmark::registerBenchmark<double, float, float>("hypot_f64_f32_f32", CallHypot{}, n);
    benchmark::registerBenchmark<float, double, double>("hypotf_f32_f64_f64", CallHypotf{}, n);
  }

}  // namespace math::hypot
