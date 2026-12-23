#include "Vec3.hh"

#include <algorithm>
#include <cmath>

#include "Math.hh"

auto Vec3::XAxis() -> Vec3 const& {
  static Vec3 x = {1, 0, 0};
  return x;
}

auto Vec3::YAxis() -> Vec3 const& {
  static Vec3 y = {0, 1, 0};
  return y;
}

auto Vec3::ZAxis() -> Vec3 const& {
  static Vec3 z = {0, 0, 1};
  return z;
}

auto Vec3::Right() -> Vec3 const& {
  return XAxis();
}

auto Vec3::Up() -> Vec3 const& {
  return YAxis();
}

auto Vec3::Forward() -> Vec3 const& {
  return ZAxis();
}

auto Vec3::IsNearlyZero() const -> bool {
  return Math::IsNearlyZero(X) && Math::IsNearlyZero(Y) &&
         Math::IsNearlyZero(Z);
}

void Vec3::Normalize() {
  if (!IsNearlyZero()) {
    float inv = 1.0F / Length();
    X *= inv;
    Y *= inv;
    Z *= inv;
  }
}

auto Vec3::Normalized() const -> Vec3 {
  Vec3 ret = *this;
  ret.Normalize();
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
  return Math::IsNearlyEqual(l.X,r.X) &&
    Math::IsNearlyEqual(l.Y, r.Y) &&
    Math::IsNearlyEqual(l.Z, r.Z);
}

auto Vec3::Dot(Vec3 const& a, Vec3 const& b) -> float {
  return a.X * b.X + a.Y * b.Y + a.Z * b.Z;
}

auto Vec3::LengthSquare() const -> float {
  return X * X + Y * Y + Z * Z;
}

auto Vec3::Length() const -> float {
  return std::sqrtf(LengthSquare());
}

auto Vec3::Angle(Vec3 const& l, Vec3 const& r) -> float {
  float angle = 0;
  if (!l.IsNearlyZero() && !r.IsNearlyZero()) {
    float dot = Vec3::Dot(l, r);
    float len = l.Length() * r.Length();
    // NOTE: Clamp because floating point numbers may round below -1
    // or above 1
    angle = std::acosf(std::clamp(dot / len, -1.0F, 1.0F));
  }
  return angle;
}

auto Vec3::Project(Vec3 const& a, Vec3 const& b) -> Vec3 {
  Vec3 ret;
  if (!b.IsNearlyZero()) {
    float scale = Vec3::Dot(a, b) / b.LengthSquare();
    ret = b * scale;
  }
  return ret;
}

auto Vec3::Reject(Vec3 const& a, Vec3 const& b) -> Vec3 {
  Vec3 projection = Project(a, b);
  return a - projection;
}

auto Vec3::Reflect(Vec3 const& v, Vec3 const& n) -> Vec3 {
  Vec3 ret;
  if (!n.IsNearlyZero()) {
    float scale = Vec3::Dot(v, n) / n.LengthSquare();
    Vec3 proj2 = n * (scale * 2.0F);
    ret = v - proj2;
  }
  return ret;
}

auto Vec3::Cross(Vec3 const& a, Vec3 const& b) -> Vec3 {
  return Vec3(a.Y * b.Z - a.Z * b.Y,
              a.Z * b.X - a.X * b.Z,
              a.X * b.Y - a.Y * b.X);
}

auto Vec3::Lerp(Vec3 const& src, Vec3 const& dst, float t) -> Vec3 {
  return Vec3(src.X + (dst.X - src.X) * t,
              src.Y + (dst.Y - src.Y) * t,
              src.Z + (dst.Z - src.Z) * t);
}

// NOTE: Unreal Engine and Godot use a different method basing on
// rotation.  See `SlerpVectorToDirection` and `SlerpNormals` in
// UnrealMath.cpp in Unreal, and `Vector3::slerp` in vector3.h in
// Godot. This implementation is based on the Wikipedia entry of
// slerp, see
// https://en.wikipedia.org/wiki/Spherical_linear_interpolation#Geometric_slerp
// The current implementation has the issue that it produces a zero
// vector when the two input vectors are opposite. May change to the
// rotation based solution in the future. Also, there are redundant
// sqrtf calls here, optimize for performance, but the current code is
// more readable.
auto Vec3::Slerp(Vec3 const& src, Vec3 const& dst, float t) -> Vec3 {
  Vec3 src_norm = src.Normalized();
  Vec3 dst_norm = dst.Normalized();

  float theta = Angle(src_norm, dst_norm);
  float sin_theta = std::sinf(theta);
  if (Math::IsNearlyZero(sin_theta)) {
    return Lerp(src, dst, t);
  }

  float a = std::sinf((1.0F - t) * theta) / sin_theta;
  float b = std::sinf(t * theta) / sin_theta;
  Vec3 ret = src_norm * a + dst_norm * b;

  // Interpolating length independently.
  float initial_length = src.Length();
  float result_length =
      initial_length + t * (dst.Length() - initial_length);
  return ret * result_length;
}

auto Vec3::Nlerp(Vec3 const& src, Vec3 const& dst, float t) -> Vec3 {
  return Lerp(src, dst, t).Normalized();
}
