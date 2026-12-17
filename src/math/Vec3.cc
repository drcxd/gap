#include "Vec3.hh"

#include <cmath>

void Vec3::Normalize() {
  float length_square = LengthSquare(*this);
  if (length_square >= Epsilon) {
    float inv = 1 / sqrtf(length_square);
    X *= inv;
    Y *= inv;
    Z *= inv;
  }
}

auto Vec3::Normalized() -> Vec3 {
  Vec3 ret;
  float length_square = LengthSquare(*this);
  if (length_square >= Epsilon) {
    float inv = 1 / sqrtf(length_square);
    ret.X = X * inv;
    ret.Y = Y * inv;
    ret.Z = Z * inv;
  }
  return ret;
}

auto operator+(Vec3 const& l, Vec3 const& r) -> Vec3 {
  return Vec3{l.X + r.X, l.Y + r.Y, l.Z + r.Z};
}

auto operator-(Vec3 const& l, Vec3 const& r) -> Vec3 {
  return Vec3{l.X - r.X, l.Y - r.Y, l.Z - r.Z};
}

auto operator*(Vec3 const& v, float f) -> Vec3 {
  return Vec3{v.X * f, v.Y * f, v.Z * f};
}

auto operator*(Vec3 const& l, Vec3 const& r) -> Vec3 {
  return Vec3(l.X * r.X, l.Y * r.Y, l.Z * r.Z);
}

auto Dot(Vec3 const& l, Vec3 const& r) -> float {
  return l.X * r.X + l.Y * r.Y + l.Z * r.Z;
}

auto LengthSquare(Vec3 const& v) -> float {
  return v.X * v.X + v.Y * v.Y + v.Z * v.Z;
}

auto Length(Vec3 const& v) -> float {
  float length_square = LengthSquare(v);
  if (length_square < Vec3::Epsilon) {
    return 0;
  }
  return sqrtf(length_square);
}

auto Angle(Vec3 const& l, Vec3 const& r) -> float {
  float angle = 0;
  float length_square_l = LengthSquare(l);
  float length_square_r = LengthSquare(r);
  if (length_square_l > Vec3::Epsilon && length_square_r > Vec3::Epsilon) {
    float dot = Dot(l, r);
    float len = sqrtf(length_square_l) * sqrtf(length_square_r);
    angle = acosf(dot / len);
  }
  return angle;
}
