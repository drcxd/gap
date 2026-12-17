#include "Math.hh"

#include <cmath>
#include <bit>
#include <limits>

namespace Math {

auto IsNearlyEqual(float a,
                   float b,
                   float fixed_epsilon,
                   int ulps_epsilon) -> bool {
  float const diff = std::fabs(a - b);
  if (diff <= fixed_epsilon) {
    return true;
  }
  return UlpsDistance(a, b) <= ulps_epsilon;
}

/**
 * Implementation adapted from
 * https://bitbashing.io/comparing-floats.html.
 */
auto UlpsDistance(float a, float b) -> int {
  // If they are exactly equal, no need to compare, also handles
  // +0 == -0.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wfloat-equal"
  if (a == b) {
    return 0;
  }
#pragma GCC diagnostic pop

  auto constexpr max = std::numeric_limits<int>::max();

  // If anyone is nan or inf, return max.
  if (std::isnan(a) || std::isnan(b) || std::isinf(a) ||
      std::isinf(b)) {
    return max;
  }

  static_assert(sizeof(int) == sizeof(float));
  int ia = std::bit_cast<int>(a);
  int ib = std::bit_cast<int>(b);

  // Do not compare floats with different sign
  if ((ia < 0) != (ib < 0)) {
    return max;
  }

  int distance = ia - ib;
  if (distance < 0) {
    distance = -distance;
  }
  return distance;
}

}
