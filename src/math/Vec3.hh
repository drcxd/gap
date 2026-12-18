#pragma once

#include <array>

struct Vec3 {
  union {
    struct {
      float X = 0;
      float Y = 0;
      float Z = 0;
    };
    // float V[3]; // TODO: This is undefined behavior?
    std::array<float, 3> V;
  };

  inline Vec3() : X(0), Y(0), Z(0) {}
  inline Vec3(float x, float y, float z) : X(x), Y(y), Z(z) {}
  /**
   * The caller has to ensure the argument is valid!
   */
  inline Vec3(float const* v) : X(v[0]), Y(v[1]), Z(v[2]) {}

  /**
   * Why this constant? See
   * https://bitbashing.io/comparing-floats.html for more details.
   */
  static constexpr float Epsilon = 0.000001F;

  void Normalize();
  auto Normalized() const -> Vec3;
};

auto operator+(Vec3 const& l, Vec3 const& r) -> Vec3;
auto operator-(Vec3 const& l, Vec3 const& r) -> Vec3;
auto operator*(Vec3 const& v, float f) -> Vec3;
auto operator*(float f, Vec3 const& v) -> Vec3;
auto operator*(Vec3 const& l, Vec3 const& r) -> Vec3;
auto operator==(Vec3 const& l, Vec3 const& r) -> bool;
auto operator!=(Vec3 const& l, Vec3 const& r) -> bool;
auto Dot(Vec3 const& l, Vec3 const& r) -> float;
auto LengthSquare(Vec3 const& v) -> float;
auto Length(Vec3 const& v) -> float;
auto Angle(Vec3 const& l, Vec3 const& r) -> float;
auto Project(Vec3 const& a, Vec3 const& b) -> Vec3;
auto Reject(Vec3 const& a, Vec3 const& b) -> Vec3;
auto Reflect(Vec3 const& v, Vec3 const& n) -> Vec3;
auto Cross(Vec3 const& a, Vec3 const& b) -> Vec3;
auto Lerp(Vec3 const& src, Vec3 const& dst, float t) -> Vec3;
auto Slerp(Vec3 const& src, Vec3 const& dst, float t) -> Vec3;
/**
 * Nlerp is often a better choice than Slerp. Only use Slerp when
 * constant velocity is required. This function may return a zero
 * vector!
 */
auto Nlerp(Vec3 const& src, Vec3 const& dst, float t) -> Vec3;
