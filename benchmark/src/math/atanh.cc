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
#include "xtd/math/atanh.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallAtanh {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=-1, .hi=1};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::atanh(args...);
    }
  };

  struct CallAtanhf {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=-1, .hi=1};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::atanhf(args...);
    }
  };

  struct CallAtanhf16 {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=-1, .hi=1};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::atanhf16(args...);
    }
  };

}  // namespace

namespace math::atanh {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("atanh_f16", CallAtanh{}, n);
    benchmark::registerBenchmark<float, float>("atanh_f32", CallAtanh{}, n);
    benchmark::registerBenchmark<double, double>("atanh_f64", CallAtanh{}, n);
    benchmark::registerBenchmark<double, int>("atanh_f64_i32", CallAtanh{}, n);
    benchmark::registerBenchmark<float, double>("atanhf_f32_f64", CallAtanhf{}, n);
    benchmark::registerBenchmark<float, int>("atanhf_f32_i32", CallAtanhf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("atanhf16_f16_f32", CallAtanhf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("atanhf16_f16_f64", CallAtanhf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("atanh_f16", CallAtanh{});
    benchmark::registerLatencyBenchmark<float>("atanh_f32", CallAtanh{});
    benchmark::registerLatencyBenchmark<double>("atanh_f64", CallAtanh{});
  }

}  // namespace math::atanh
