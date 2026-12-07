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
#include "xtd/math/acosh.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallAcosh {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=1, .hi=65504};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::acosh(args...);
    }
  };

  struct CallAcoshf {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=1, .hi=65504};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::acoshf(args...);
    }
  };

  struct CallAcoshf16 {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=1, .hi=65504};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::acoshf16(args...);
    }
  };

}  // namespace

namespace math::acosh {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("acosh_f16", CallAcosh{}, n);
    benchmark::registerBenchmark<float, float>("acosh_f32", CallAcosh{}, n);
    benchmark::registerBenchmark<double, double>("acosh_f64", CallAcosh{}, n);
    benchmark::registerBenchmark<double, int>("acosh_f64_i32", CallAcosh{}, n);
    benchmark::registerBenchmark<float, double>("acoshf_f32_f64", CallAcoshf{}, n);
    benchmark::registerBenchmark<float, int>("acoshf_f32_i32", CallAcoshf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("acoshf16_f16_f32", CallAcoshf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("acoshf16_f16_f64", CallAcoshf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("acosh_f16", CallAcosh{});
    benchmark::registerLatencyBenchmark<float>("acosh_f32", CallAcosh{});
    benchmark::registerLatencyBenchmark<double>("acosh_f64", CallAcosh{});
  }

}  // namespace math::acosh
