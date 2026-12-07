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
#include "xtd/algorithm/clamp.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallClamp {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::clamp(args...);
    }
  };

}  // namespace

namespace algorithm::clamp {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t, xtd::float16_t, xtd::float16_t>("clamp_f16_f16_f16_f16", CallClamp{}, n);
    benchmark::registerBenchmark<float, float, float, float>("clamp_f32_f32_f32_f32", CallClamp{}, n);
    benchmark::registerBenchmark<double, double, double, double>("clamp_f64_f64_f64_f64", CallClamp{}, n);
  }

}  // namespace algorithm::clamp
