#pragma once

template <typename T> struct TVec4 {
  union {
    struct {
      T X;
      T Y;
      T Z;
      T W;
    };
    T V[4];
  };
  inline TVec4(): X(T(0)), Y(T(0)), Z(T(0)), W(T(0)) {}
  inline TVec4(T x, T y, T z, T w) : X(x), Y(y), Z(z), W(w) {}
  inline TVec4(T const* v) : X(v[0]), Y(v[1]), Z(v[2]), W(v[3]) {}
};

typedef TVec4<float> Vec4;
typedef TVec4<int> IVec4;
typedef TVec4<unsigned int> UIVec4;
