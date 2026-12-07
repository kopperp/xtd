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
#include "xtd/math/floor.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallFloor {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::floor(args...);
    }
  };

  struct CallFloorf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::floorf(args...);
    }
  };

  struct CallFloorf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::floorf16(args...);
    }
  };

}  // namespace

namespace math::floor {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("floor_f16", CallFloor{}, n);
    benchmark::registerBenchmark<float, float>("floor_f32", CallFloor{}, n);
    benchmark::registerBenchmark<double, double>("floor_f64", CallFloor{}, n);
    benchmark::registerBenchmark<double, int>("floor_f64_i32", CallFloor{}, n);
    benchmark::registerBenchmark<float, double>("floorf_f32_f64", CallFloorf{}, n);
    benchmark::registerBenchmark<float, int>("floorf_f32_i32", CallFloorf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("floorf16_f16_f32", CallFloorf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("floorf16_f16_f64", CallFloorf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("floor_f16", CallFloor{});
    benchmark::registerLatencyBenchmark<float>("floor_f32", CallFloor{});
    benchmark::registerLatencyBenchmark<double>("floor_f64", CallFloor{});
  }

}  // namespace math::floor
