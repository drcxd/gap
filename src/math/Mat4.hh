#pragma once

#include "Vec4.hh"
#include "Vec3.hh"

/**
 * A column-major matrix implementation. Column-major means the first
 * four elements in `V` is the first column of the matrix,
 * etc.. Matrices are multiplied right to left.
 */
struct Mat4 {
  static unsigned constexpr DIM = 4;
  static unsigned constexpr DIMSQ = DIM * DIM;
  // Vec4 Right;
  // Vec4 Up;
  // Vec4 Forward;
  // Vec4 Position;
  float V[DIMSQ]{};

  static auto Identity() -> Mat4;
  static auto Frustum(float left,
                      float right,
                      float bottom,
                      float top,
                      float near,
                      float far) -> Mat4;
  static auto Perspective(float fov,
                          float aspect,
                          float near,
                          float far) -> Mat4;
  static auto Ortho(float left,
                    float right,
                    float bottom,
                    float top,
                    float near,
                    float far) -> Mat4;
  static auto LookAt(Vec3 const& position,
                     Vec3 const& target,
                     Vec3 const& up) -> Mat4;

  auto Right() const -> Vec3;
  auto Up() const -> Vec3;
  auto Forward() const -> Vec3;

  auto Row(unsigned row) const -> Vec4;
  auto Column(unsigned col) const -> Vec4;

  auto Transform(Vec4 const& v) const -> Vec4;
  auto Transform(Vec3 const& p, float *w) const -> Vec3;
  auto TransformVector(Vec3 const& v) const -> Vec3;
  auto TransformPoint(Vec3 const& p) const -> Vec3;

  void Transpose();
  auto Transposed() const -> Mat4;

  auto Determinant() const -> float;

  auto Adjugate() const -> Mat4;

  void Invert();
  auto Inverse() const -> Mat4;
};

auto operator==(Mat4 const& l, Mat4 const& r) -> bool;
auto operator+(Mat4 const& l, Mat4 const& r) -> Mat4;
auto operator*(Mat4 const& m, float s) -> Mat4;
auto operator*(float s, Mat4 const& m) -> Mat4;
auto operator*(Mat4 const& l, Mat4 const& r) -> Mat4;
auto operator*(Mat4 const& m, Vec4 const& v) -> Vec4;
