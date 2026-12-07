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
#include "xtd/math/rint.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallRint {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::rint(args...);
    }
  };

  struct CallRintf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::rintf(args...);
    }
  };

  struct CallRintf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::rintf16(args...);
    }
  };

}  // namespace

namespace math::rint {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("rint_f16", CallRint{}, n);
    benchmark::registerBenchmark<float, float>("rint_f32", CallRint{}, n);
    benchmark::registerBenchmark<double, double>("rint_f64", CallRint{}, n);
    benchmark::registerBenchmark<double, int>("rint_f64_i32", CallRint{}, n);
    benchmark::registerBenchmark<float, double>("rintf_f32_f64", CallRintf{}, n);
    benchmark::registerBenchmark<float, int>("rintf_f32_i32", CallRintf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("rintf16_f16_f32", CallRintf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("rintf16_f16_f64", CallRintf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("rint_f16", CallRint{});
    benchmark::registerLatencyBenchmark<float>("rint_f32", CallRint{});
    benchmark::registerLatencyBenchmark<double>("rint_f64", CallRint{});
  }

}  // namespace math::rint
