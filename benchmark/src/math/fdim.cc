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
#include "xtd/math/fdim.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallFdim {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fdim(args...);
    }
  };

  struct CallFdimf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fdimf(args...);
    }
  };

}  // namespace

namespace math::fdim {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<float, float, float>("fdim_f32_f32_f32", CallFdim{}, n);
    benchmark::registerBenchmark<double, double, double>("fdim_f64_f64_f64", CallFdim{}, n);
    benchmark::registerBenchmark<double, float, float>("fdim_f64_f32_f32", CallFdim{}, n);
    benchmark::registerBenchmark<float, double, double>("fdimf_f32_f64_f64", CallFdimf{}, n);
  }

}  // namespace math::fdim
