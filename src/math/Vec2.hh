#pragma once

template <typename T> struct TVec2 {
  union {
    struct {
      T X;
      T Y;
    };
    T V[2];
  };
  inline TVec2() : X(T(0)) , Y(T(0)) {}
  inline TVec2(T x, T y) : X(x), Y(y) {}
  inline TVec2(T const* v) : X(v[0]), Y(v[1]) {}
};

typedef TVec2<float> Vec2;
typedef TVec2<int> IVec2;
