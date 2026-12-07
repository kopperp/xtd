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
#include "xtd/math/log.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallLog {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=1, .hi=65504};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::log(args...);
    }
  };

  struct CallLogf {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=1, .hi=65504};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::logf(args...);
    }
  };

  struct CallLogf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::logf16(args...);
    }
  };

}  // namespace

namespace math::log {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("log_f16", CallLog{}, n);
    benchmark::registerBenchmark<float, float>("log_f32", CallLog{}, n);
    benchmark::registerBenchmark<double, double>("log_f64", CallLog{}, n);
    benchmark::registerBenchmark<double, int>("log_f64_i32", CallLog{}, n);
    benchmark::registerBenchmark<float, double>("logf_f32_f64", CallLogf{}, n);
    benchmark::registerBenchmark<float, int>("logf_f32_i32", CallLogf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("logf16_f16_f32", CallLogf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("logf16_f16_f64", CallLogf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("log_f16", CallLog{});
    benchmark::registerLatencyBenchmark<float>("log_f32", CallLog{});
    benchmark::registerLatencyBenchmark<double>("log_f64", CallLog{});
  }

}  // namespace math::log
