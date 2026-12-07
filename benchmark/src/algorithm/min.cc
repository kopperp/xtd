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
#include "xtd/algorithm/min.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallMin {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::min(args...);
    }
  };

}  // namespace

namespace algorithm::min {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t, xtd::float16_t>("min_f16_f16_f16", CallMin{}, n);
    benchmark::registerBenchmark<float, float, float>("min_f32_f32_f32", CallMin{}, n);
    benchmark::registerBenchmark<double, double, double>("min_f64_f64_f64", CallMin{}, n);
  }

}  // namespace algorithm::min
