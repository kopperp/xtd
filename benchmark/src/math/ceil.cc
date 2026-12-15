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
#include "xtd/math/ceil.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallCeil {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::ceil(args...);
    }
  };

  struct CallCeilf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::ceilf(args...);
    }
  };

  struct CallCeilf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::ceilf16(args...);
    }
  };

}  // namespace

namespace math::ceil {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("ceil_f16", CallCeil{}, n);
    benchmark::registerBenchmark<float, float>("ceil_f32", CallCeil{}, n);
    benchmark::registerBenchmark<double, double>("ceil_f64", CallCeil{}, n);
    benchmark::registerBenchmark<double, int>("ceil_f64_i32", CallCeil{}, n);
    benchmark::registerBenchmark<float, double>("ceilf_f32_f64", CallCeilf{}, n);
    benchmark::registerBenchmark<float, int>("ceilf_f32_i32", CallCeilf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("ceilf16_f16_f32", CallCeilf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("ceilf16_f16_f64", CallCeilf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("ceil_f16", CallCeil{});
    benchmark::registerLatencyBenchmark<float>("ceil_f32", CallCeil{});
    benchmark::registerLatencyBenchmark<double>("ceil_f64", CallCeil{});
  }

}  // namespace math::ceil
