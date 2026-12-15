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
#include "xtd/math/copysign.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallCopysign {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::copysign(args...);
    }
  };

  struct CallCopysignf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::copysignf(args...);
    }
  };

}  // namespace

namespace math::copysign {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<float, float, float>("copysign_f32_f32_f32", CallCopysign{}, n);
    benchmark::registerBenchmark<double, double, double>("copysign_f64_f64_f64", CallCopysign{}, n);
    benchmark::registerBenchmark<double, float, float>("copysign_f64_f32_f32", CallCopysign{}, n);
    benchmark::registerBenchmark<float, double, double>("copysignf_f32_f64_f64", CallCopysignf{}, n);
  }

}  // namespace math::copysign
