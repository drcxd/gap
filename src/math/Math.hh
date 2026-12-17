#pragma once

#include <cmath>

namespace Math {
  float constexpr Epsilon = 0.000001F;
  int constexpr UlpsEpsilon = 4;

  /**
   * Comparing two floats depends on their actual
   * value.
   */
  auto IsNearlyEqual(float a,
                     float b,
                     float fixed_epsilon = Epsilon,
                     int ulps_epsilon = UlpsEpsilon) -> bool;

  inline auto IsNearlyZero(float a, float epsilon = Epsilon) -> bool {
    return std::fabs(a) <= epsilon;
  }

  /**
   * Compute the units of least precision (ULPs) between two floats.
   */
  auto UlpsDistance(float a, float b) -> int;
}
