#pragma once

template <typename T>
struct TVec4 {
  T X = 0;
  T Y = 0;
  T Z = 0;
  T W = 0;
  inline TVec4() = default;
  inline TVec4(T x, T y, T z, T w) : X(x), Y(y), Z(z), W(w) {}
};

typedef TVec4<float> Vec4;
typedef TVec4<int> IVec4;
typedef TVec4<unsigned int> UIVec4;
