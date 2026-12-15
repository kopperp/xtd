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
#include "xtd/algorithm/max.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallMax {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::max(args...);
    }
  };

}  // namespace

namespace algorithm::max {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t, xtd::float16_t>("max_f16_f16_f16", CallMax{}, n);
    benchmark::registerBenchmark<float, float, float>("max_f32_f32_f32", CallMax{}, n);
    benchmark::registerBenchmark<double, double, double>("max_f64_f64_f64", CallMax{}, n);
  }

}  // namespace algorithm::max
