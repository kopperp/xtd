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
#include "xtd/math/remainder.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallRemainder {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::remainder(args...);
    }
  };

  struct CallRemainderf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::remainderf(args...);
    }
  };

}  // namespace

namespace math::remainder {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<float, float, float>("remainder_f32_f32_f32", CallRemainder{}, n);
    benchmark::registerBenchmark<double, double, double>("remainder_f64_f64_f64", CallRemainder{}, n);
    benchmark::registerBenchmark<double, float, float>("remainder_f64_f32_f32", CallRemainder{}, n);
    benchmark::registerBenchmark<float, double, double>("remainderf_f32_f64_f64", CallRemainderf{}, n);
  }

}  // namespace math::remainder
