#pragma once

struct Vec3 {
  union {
    struct {
      float X = 0;
      float Y = 0;
      float Z = 0;
    };
    float V[3];
  };

  inline Vec3() : X(0), Y(0), Z(0) {}
  inline Vec3(float x, float y, float z) : X(x), Y(y), Z(z) {}
  /**
   * The caller has to ensure the argument is valid!
   */
  inline Vec3(float* v) : X(v[0]), Y(v[1]), Z(v[2]) {}

  /**
   * Why this constant? See
   * https://bitbashing.io/comparing-floats.html for more details.
   */
  static constexpr float Epsilon = 0.000001;

  void Normalize();
  auto Normalized() -> Vec3;
};

auto operator+(Vec3 const& l, Vec3 const& r) -> Vec3;
auto operator-(Vec3 const& l, Vec3 const& r) -> Vec3;
auto operator*(Vec3 const& v, float f) -> Vec3;
auto operator*(Vec3 const& l, Vec3 const& r) -> Vec3;
auto Dot(Vec3 const& l, Vec3 const& r) -> float;
auto LengthSquare(Vec3 const& v) -> float;
auto Length(Vec3 const& v) -> float;
auto Angle(Vec3 const& l, Vec3 const& r) -> float;
