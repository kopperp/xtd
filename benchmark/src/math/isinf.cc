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
#include "xtd/math/isinf.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallIsinf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::isinf(args...);
    }
  };

}  // namespace

namespace math::isinf {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<float, float>("isinf_f32", CallIsinf{}, n);
    benchmark::registerBenchmark<float, double>("isinf_f32_f64", CallIsinf{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<float>("isinf_f32", CallIsinf{});
    benchmark::registerLatencyBenchmark<double>("isinf_f64", CallIsinf{});
  }

}  // namespace math::isinf
