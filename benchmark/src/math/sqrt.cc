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
#include "xtd/math/sqrt.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallSqrt {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=0, .hi=65505};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::sqrt(args...);
    }
  };

  struct CallSqrtf {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=0, .hi=65505};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::sqrtf(args...);
    }
  };

  struct CallSqrtf16 {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=0, .hi=65505};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::sqrtf16(args...);
    }
  };

}  // namespace

namespace math::sqrt {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("sqrt_f16", CallSqrt{}, n);
    benchmark::registerBenchmark<float, float>("sqrt_f32", CallSqrt{}, n);
    benchmark::registerBenchmark<double, double>("sqrt_f64", CallSqrt{}, n);
    benchmark::registerBenchmark<double, int>("sqrt_f64_i32", CallSqrt{}, n);
    benchmark::registerBenchmark<float, double>("sqrtf_f32_f64", CallSqrtf{}, n);
    benchmark::registerBenchmark<float, int>("sqrtf_f32_i32", CallSqrtf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("sqrtf16_f16_f32", CallSqrtf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("sqrtf16_f16_f64", CallSqrtf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("sqrt_f16", CallSqrt{});
    benchmark::registerLatencyBenchmark<float>("sqrt_f32", CallSqrt{});
    benchmark::registerLatencyBenchmark<double>("sqrt_f64", CallSqrt{});
  }

}  // namespace math::sqrt
