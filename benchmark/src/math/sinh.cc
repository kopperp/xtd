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
#include "xtd/math/sinh.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallSinh {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::sinh(args...);
    }
  };

  struct CallSinhf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::sinhf(args...);
    }
  };

  struct CallSinhf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::sinhf16(args...);
    }
  };

}  // namespace

namespace math::sinh {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("sinh_f16", CallSinh{}, n);
    benchmark::registerBenchmark<float, float>("sinh_f32", CallSinh{}, n);
    benchmark::registerBenchmark<double, double>("sinh_f64", CallSinh{}, n);
    benchmark::registerBenchmark<double, int>("sinh_f64_i32", CallSinh{}, n);
    benchmark::registerBenchmark<float, double>("sinhf_f32_f64", CallSinhf{}, n);
    benchmark::registerBenchmark<float, int>("sinhf_f32_i32", CallSinhf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("sinhf16_f16_f32", CallSinhf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("sinhf16_f16_f64", CallSinhf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("sinh_f16", CallSinh{});
    benchmark::registerLatencyBenchmark<float>("sinh_f32", CallSinh{});
    benchmark::registerLatencyBenchmark<double>("sinh_f64", CallSinh{});
  }

}  // namespace math::sinh
