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
#include "xtd/math/fmod.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallFmod {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fmod(args...);
    }
  };

  struct CallFmodf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fmodf(args...);
    }
  };

  struct CallFmodf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::fmodf16(args...);
    }
  };

}  // namespace

namespace math::fmod {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t, xtd::float16_t>("fmod_f16_f16_f16", CallFmod{}, n);
    benchmark::registerBenchmark<float, float, float>("fmod_f32_f32_f32", CallFmod{}, n);
    benchmark::registerBenchmark<double, double, double>("fmod_f64_f64_f64", CallFmod{}, n);
    benchmark::registerBenchmark<double, float, float>("fmod_f64_f32_f32", CallFmod{}, n);
    benchmark::registerBenchmark<float, double, double>("fmodf_f32_f64_f64", CallFmodf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float, float>("fmodf16_f16_f32_f32", CallFmodf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double, double>("fmodf16_f16_f64_f64", CallFmodf16{}, n);
  }

}  // namespace math::fmod
