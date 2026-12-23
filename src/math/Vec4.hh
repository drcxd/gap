#pragma once

template <typename T>
struct TVec4 {
  T X = 0;
  T Y = 0;
  T Z = 0;
  T W = 0;
  inline TVec4() = default;
  inline TVec4(T x, T y, T z, T w) : X(x), Y(y), Z(z), W(w) {}

  static auto Dot(TVec4<T> const& l, TVec4<T> const& r) -> float {
    return l.X * r.X + l.Y * r.Y + l.Z * r.Z + l.W * r.W;
  }
};

using Vec4 = TVec4<float>;
using IVec4 = TVec4<int>;
using UIVec4 =TVec4<unsigned int>;
