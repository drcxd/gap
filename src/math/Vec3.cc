#include "Vec3.hh"

#include <algorithm>
#include <cmath>

void Vec3::Normalize() {
  float length_square = LengthSquare(*this);
  // TODO: Consider comparing with square of Epsilon. Also check other
  // usage of Epsilon.
  if (length_square >= Epsilon) {
    float inv = 1 / sqrtf(length_square);
    X *= inv;
    Y *= inv;
    Z *= inv;
  }
  // NOTE: Maybe it is better to set the vector to 0
}

auto Vec3::Normalized() const -> Vec3 {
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

auto operator*(float f, Vec3 const& v) -> Vec3 {
  return v * f;
}

auto operator*(Vec3 const& l, Vec3 const& r) -> Vec3 {
  return Vec3(l.X * r.X, l.Y * r.Y, l.Z * r.Z);
}

auto operator==(Vec3 const& l, Vec3 const& r) -> bool {
  Vec3 diff = l - r;
  return LengthSquare(diff) < Vec3::Epsilon;
}

auto operator!=(Vec3 const& l, Vec3 const& r) -> bool {
  return !(l == r);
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
  if (length_square_l > Vec3::Epsilon &&
      length_square_r > Vec3::Epsilon) {
    float dot = Dot(l, r);
    float len = sqrtf(length_square_l) * sqrtf(length_square_r);
    // NOTE: Clamp because floating point numbers may round below -1
    // or above 1
    angle = acosf(std::clamp(dot / len, -1.0F, 1.0F));
  }
  return angle;
}

auto Project(Vec3 const& a, Vec3 const& b) -> Vec3 {
  Vec3 ret;
  float length_square = LengthSquare(b);
  if (length_square > Vec3::Epsilon) {
    float scale = Dot(a, b) / length_square;
    ret = b * scale;
  }
  return ret;
}

auto Reject(Vec3 const& a, Vec3 const& b) -> Vec3 {
  Vec3 projection = Project(a, b);
  return a - projection;
}

auto Reflect(Vec3 const& v, Vec3 const& n) -> Vec3 {
  Vec3 ret;
  float length_square = LengthSquare(n);
  if (length_square > Vec3::Epsilon) {
    float scale = Dot(v, n) / length_square;
    Vec3 proj2 = n * (scale * 2);
    ret = v - proj2;
  }
  return ret;
}

auto Cross(Vec3 const& a, Vec3 const& b) -> Vec3 {
  return Vec3(a.Y * b.Z - a.Z * b.Y,
              a.Z * b.X - a.X * b.Z,
              a.X * b.Y - a.Y * b.X);
}

auto Lerp(Vec3 const& src, Vec3 const& dst, float t) -> Vec3 {
  return Vec3(src.X + (dst.X - src.X) * t,
              src.Y + (dst.Y - src.Y) * t,
              src.Z + (dst.Z - src.Z) * t);
}

// NOTE: Unreal Engine use a totally different implementation for
// Slerp. See `SlerpVectorToDirection` and `SlerpNormals` in
// UnrealMath.cpp.
auto Slerp(Vec3 const& src, Vec3 const& dst, float t) -> Vec3 {
  if (t < 0.01) {
    return Lerp(src, dst, t);
  }

  Vec3 src_norm = src.Normalized();
  Vec3 dst_norm = dst.Normalized();

  // NOTE: What should we do when theta is almost zero?
  float theta = Angle(src_norm, dst_norm);
  float sin_theta = sinf(theta);
  if (sin_theta < Vec3::Epsilon) {
    return Lerp(src, dst, t);
  }

  float a = sinf((1 - t) * theta) / sin_theta;
  float b = sinf(t * theta) / sin_theta;

  return src * a + dst * b;
}

auto Nlerp(Vec3 const& src, Vec3 const& dst, float t) -> Vec3 {
  return Lerp(src, dst, t).Normalized();
}
