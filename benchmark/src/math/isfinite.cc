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
#include "xtd/math/isfinite.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallIsfinite {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::isfinite(args...);
    }
  };

}  // namespace

namespace math::isfinite {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<bool, xtd::float16_t>("isfinite_gen_f16", CallIsfinite{}, n);
    benchmark::registerBenchmark<int, float>("isfinite_i32_f32", CallIsfinite{}, n);
    benchmark::registerBenchmark<int, double>("isfinite_i32_f64", CallIsfinite{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("isfinite_f16", CallIsfinite{});
    benchmark::registerLatencyBenchmark<float>("isfinite_f32", CallIsfinite{});
    benchmark::registerLatencyBenchmark<double>("isfinite_f64", CallIsfinite{});
  }

}  // namespace math::isfinite
