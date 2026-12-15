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
#include "xtd/math/trunc.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallTrunc {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::trunc(args...);
    }
  };

  struct CallTruncf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::truncf(args...);
    }
  };

  struct CallTruncf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::truncf16(args...);
    }
  };

}  // namespace

namespace math::trunc {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("trunc_f16", CallTrunc{}, n);
    benchmark::registerBenchmark<float, float>("trunc_f32", CallTrunc{}, n);
    benchmark::registerBenchmark<double, double>("trunc_f64", CallTrunc{}, n);
    benchmark::registerBenchmark<double, int>("trunc_f64_i32", CallTrunc{}, n);
    benchmark::registerBenchmark<float, double>("truncf_f32_f64", CallTruncf{}, n);
    benchmark::registerBenchmark<float, int>("truncf_f32_i32", CallTruncf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("truncf16_f16_f32", CallTruncf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("truncf16_f16_f64", CallTruncf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("trunc_f16", CallTrunc{});
    benchmark::registerLatencyBenchmark<float>("trunc_f32", CallTrunc{});
    benchmark::registerLatencyBenchmark<double>("trunc_f64", CallTrunc{});
  }

}  // namespace math::trunc
