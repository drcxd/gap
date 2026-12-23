#pragma once

#include "Mat4.hh"
#include "Vec3.hh"

struct Quat {
  float X = 0;
  float Y = 0;
  float Z = 0;
  float W = 1;

  Quat() = default;
  Quat(float x, float y, float z, float w) : X(x), Y(y), Z(z), W(w) {}
  Quat(Vec3 axis, float angle);
  explicit Quat(Mat4 const& m);

  auto Vector() const -> Vec3 { return {X, Y, Z}; }
  auto Scalar() const -> float { return W; }

  auto Axis() const -> Vec3;
  auto Angle() const -> float;
  auto LengthSquare() const -> float;
  auto Length() const -> float;
  auto IsNearlyZero() const -> bool;
  void Normalize();
  auto Normalized() const -> Quat;
  /**
   * For a normalized quaternion, its conjugate is its inverse.
   */
  auto Conjugate() const -> Quat;
  void Invert();
  auto Inverse() const -> Quat;

  auto ToMat4() const -> Mat4;

  static auto FromTo(Vec3 const& from, Vec3 const& to) -> Quat;
  static auto SameOrientation(Quat const& a, Quat const& b) -> bool;
  static auto Dot(Quat const& a, Quat const& b) -> float;
  /**
   * `from` and `to` should comes from the same neighborhood.
   */
  static auto Mix(Quat const& from, Quat const& to, float t) -> Quat;
  /**
   * `from` and `to` should comes from the same neighborhood.
   */
  static auto Nlerp(Quat const& from, Quat const& to, float t)
      -> Quat;
  /**
   * `from` and `to` should comes from the same neighborhood.
   */
  static auto Slerp(Quat const& from, Quat const& to, float t)
      -> Quat;
  static auto LookRotation(Vec3 const& direction, Vec3 const& up)
      -> Quat;
};

auto operator+(Quat const& a, Quat const& b) -> Quat;
auto operator-(Quat const& a, Quat const& b) -> Quat;
auto operator*(Quat const& a, float b) -> Quat;
auto operator*(float b, Quat const& a) -> Quat;
auto operator-(Quat const& q) -> Quat;
auto operator^(Quat const& q, float f) -> Quat;
auto operator==(Quat const& a, Quat const& b) -> bool;
/**
 * Left-to-right multiplication.
 */
auto operator*(Quat const& a, Quat const& b) -> Quat;
auto operator*(Quat const& q, Vec3 const& v) -> Vec3;
