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
#include "xtd/math/log1p.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallLog1p {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=0, .hi=65504};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::log1p(args...);
    }
  };

  struct CallLog1pf {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=0, .hi=65504};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::log1pf(args...);
    }
  };

  struct CallLog1pf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::log1pf16(args...);
    }
  };

}  // namespace

namespace math::log1p {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("log1p_f16", CallLog1p{}, n);
    benchmark::registerBenchmark<float, float>("log1p_f32", CallLog1p{}, n);
    benchmark::registerBenchmark<double, double>("log1p_f64", CallLog1p{}, n);
    benchmark::registerBenchmark<double, int>("log1p_f64_i32", CallLog1p{}, n);
    benchmark::registerBenchmark<float, double>("log1pf_f32_f64", CallLog1pf{}, n);
    benchmark::registerBenchmark<float, int>("log1pf_f32_i32", CallLog1pf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("log1pf16_f16_f32", CallLog1pf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("log1pf16_f16_f64", CallLog1pf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("log1p_f16", CallLog1p{});
    benchmark::registerLatencyBenchmark<float>("log1p_f32", CallLog1p{});
    benchmark::registerLatencyBenchmark<double>("log1p_f64", CallLog1p{});
  }

}  // namespace math::log1p
