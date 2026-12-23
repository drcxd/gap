#pragma once

struct Vec3 {
  float X = 0;
  float Y = 0;
  float Z = 0;

  inline Vec3() = default;
  inline Vec3(float x, float y, float z) : X(x), Y(y), Z(z) {}

  static auto XAxis() -> Vec3 const&;
  static auto YAxis() -> Vec3 const&;
  static auto ZAxis() -> Vec3 const&;
  static auto Right() -> Vec3 const&;
  static auto Up() -> Vec3 const&;
  static auto Forward() -> Vec3 const&;

  auto IsNearlyZero() const -> bool;
  void Normalize();
  auto Normalized() const -> Vec3;

  auto LengthSquare() const -> float;
  auto Length() const -> float;

  static auto Dot(Vec3 const& a, Vec3 const& b) -> float;
  static auto Cross(Vec3 const& a, Vec3 const& b) -> Vec3;
  /**
   * Returns 0 if any of `l` or `r` is a zero vector.
   */
  static auto Angle(Vec3 const& l, Vec3 const& r) -> float;
  static auto Project(Vec3 const& a, Vec3 const& b) -> Vec3;
  static auto Reject(Vec3 const& a, Vec3 const& b) -> Vec3;
  /**
   * Returns 0 if `n` is a zero vector.
   */
  static auto Reflect(Vec3 const& v, Vec3 const& n) -> Vec3;
  static auto Lerp(Vec3 const& src, Vec3 const& dst, float t) -> Vec3;
  static auto Slerp(Vec3 const& src, Vec3 const& dst, float t)
      -> Vec3;
  /**
   * Nlerp is often a better choice than Slerp. Only use Slerp when
   * constant velocity is required. This function may return a zero
   * vector!
   */
  static auto Nlerp(Vec3 const& src, Vec3 const& dst, float t)
      -> Vec3;
};

auto operator+(Vec3 const& l, Vec3 const& r) -> Vec3;
auto operator-(Vec3 const& l, Vec3 const& r) -> Vec3;
auto operator*(Vec3 const& v, float f) -> Vec3;
auto operator*(float f, Vec3 const& v) -> Vec3;
auto operator*(Vec3 const& l, Vec3 const& r) -> Vec3;
auto operator==(Vec3 const& l, Vec3 const& r) -> bool;
