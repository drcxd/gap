#pragma once

template <typename T> struct TVec2 {
  T X = 0;
  T Y = 0;
  inline TVec2() = default;
  inline TVec2(T x, T y) : X(x), Y(y) {}
};

using Vec2 = TVec2<float>;
using IVec2 = TVec2<int>;
