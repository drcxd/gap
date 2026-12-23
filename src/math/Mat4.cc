#include "Mat4.hh"

#include <utility>
#include <numbers>
#include <cmath>

#include "Math.hh"

#pragma GCC diagnostic ignored "-Wunsafe-buffer-usage"

namespace {
auto transfromInternal(Mat4 const& m, Vec3 const& v, float w)
    -> Vec3 {
  Vec4 v4{v.X, v.Y, v.Z, w};
  Vec3 ret;
  ret.X = Vec4::Dot(m.Row(0), v4);
  ret.Y = Vec4::Dot(m.Row(1), v4);
  ret.Z = Vec4::Dot(m.Row(2), v4);
  return ret;
}

/**
 * Compute the minor of element at `row` and `column`.
 */
auto minor(Mat4 const& m, unsigned row, unsigned column) -> float {
  float det = 0;
  float sub[9];
  unsigned j = 0;
  for (unsigned i = 0; i < Mat4::DIMSQ; ++i) {
    unsigned c = i / Mat4::DIM;
    unsigned r = i % Mat4::DIM;
    if (c != column && r != row) {
      sub[j++] = m.V[i];
    }
  }
  det = sub[0] * (sub[4] * sub[8] - sub[7] * sub[5]) -
    sub[3] * (sub[1] * sub[8] - sub[7] * sub[2]) +
    sub[6] * (sub[1] * sub[5] - sub[4] * sub[2]);
  return det;
}
}  // namespace

auto Mat4::Identity() -> Mat4 {
  static Mat4 Identity = {
    1, 0, 0, 0,
    0, 1, 0, 0,
    0, 0, 1, 0,
    0, 0, 0, 1
  };
  return Identity;
}

auto Mat4::Right() const -> Vec3 {
  return Vec3{V[0], V[1], V[2]};
}

auto Mat4::Up() const -> Vec3 {
  return Vec3{V[4], V[5], V[6]};
}

auto Mat4::Forward() const -> Vec3 {
  return Vec3{V[8], V[9], V[10]};
}

/**
 * See https://songho.ca/opengl/gl_projectionmatrix.html for the
 * derivation of this result.
 */
auto Mat4::Frustum(float left,
                   float right,
                   float bottom,
                   float top,
                   float near,
                   float far) -> Mat4 {
  if (Math::IsNearlyEqual(left, right) ||
      Math::IsNearlyEqual(top, bottom) ||
      Math::IsNearlyEqual(near, far) ||
      near <= 0.0F || far <= 0.0F ||
      near >= far) {
    return Mat4::Identity();
  }
  return {(2.0F * near) / (right - left), 0, 0, 0,
          0, (2.0F * near) / (top - bottom), 0, 0,
          (right + left) / (right - left), (top + bottom) / (top - bottom), (-(far + near)) / (far - near), -1,
          0, 0, (-2 * far * near) / (far - near) , 0
  };
}

auto Mat4::Perspective(float fov, float aspect, float near, float far)
    -> Mat4 {
  if (fov <= 0.0F || fov >= 180.F || aspect <= 0.0F || near <= 0.0F ||
      far <= 0.0F) {
    return Mat4::Identity();
  }
  float max_y =
      near * std::tanf(fov * std::numbers::pi_v<float> / 360.0F);
  float max_x = max_y * aspect;
  return Frustum(-max_x, max_x, -max_y, max_y, near, far);
}

auto Mat4::Ortho(float left,
                 float right,
                 float bottom,
                 float top,
                 float near,
                 float far) -> Mat4 {
  if (Math::IsNearlyEqual(left, right) ||
      Math::IsNearlyEqual(top, bottom) ||
      Math::IsNearlyEqual(near, far)) {
    return Mat4::Identity();
  }
  return {2.0F / (right - left), 0, 0, 0,
          0, 2.0F / (top - bottom), 0, 0,
          0, 0, -2.0F / (far - near), 0,
          -((right + left) / (right - left)), -((top + bottom) / (top - bottom)), -((far + near) / (far - near)), 1};
}

auto Mat4::LookAt(Vec3 const& position,
                  Vec3 const& target,
                  Vec3 const& up) -> Mat4 {
  Vec3 forward = target - position;
  if (forward.IsNearlyZero() || up.IsNearlyZero()) {
    return Mat4::Identity();
  }
  forward.Normalize();
  forward = forward * -1.0F;

  Vec3 up_unit = up.Normalized();
  Vec3 right = Vec3::Cross(up_unit, forward);
  if (right.IsNearlyZero()) {
    return Mat4::Identity();
  }
  right.Normalize();
  Vec3 up_norm = Vec3::Cross(forward, right).Normalized();

  Vec3 translation = {
    -Vec3::Dot(right, position),
    -Vec3::Dot(up_norm, position),
    -Vec3::Dot(forward, position)
  };

  return {
    right.X, up_norm.X, forward.X, 0,
    right.Y, up_norm.Y, forward.Y, 0,
    right.Z, up_norm.Z, forward.Z, 0,
    translation.X, translation.Y, translation.Z, 1,
  };
}

auto Mat4::Row(unsigned row) const -> Vec4 {
  Vec4 ret;
  if (row < DIM) {
    ret.X = V[DIM * 0 + row];
    ret.Y = V[DIM * 1 + row];
    ret.Z = V[DIM * 2 + row];
    ret.W = V[DIM * 3 + row];
  }
  return ret;
}

auto Mat4::Column(unsigned col) const -> Vec4 {
  Vec4 ret;
  if (col < DIM) {
    ret.X = V[DIM * col + 0];
    ret.Y = V[DIM * col + 1];
    ret.Z = V[DIM * col + 2];
    ret.W = V[DIM * col + 3];
  }
  return ret;
}

auto Mat4::Transform(Vec4 const& v) const -> Vec4 {
  Vec4 ret;
  ret.X = Vec4::Dot(Row(0), v);
  ret.Y = Vec4::Dot(Row(1), v);
  ret.Z = Vec4::Dot(Row(2), v);
  ret.W = Vec4::Dot(Row(3), v);
  return ret;
}

auto Mat4::TransformVector(Vec3 const& v) const -> Vec3 {
  return transfromInternal(*this, v, 0.0F);
}

auto Mat4::TransformPoint(Vec3 const& v) const -> Vec3 {
  return transfromInternal(*this, v, 1.0F);
}

auto Mat4::Transform(Vec3 const& p, float *w) const -> Vec3 {
  float ww = 0.0F;
  if (w != nullptr) {
    ww = *w;
    Vec4 v{p.X, p.Y, p.Z, *w};
    *w = Vec4::Dot(Row(3), v);
  }
  return transfromInternal(*this, p, ww);
}

void Mat4::Transpose() {
  // NOTE: Hard-coded implementation for column major matrix.
  std::swap(V[1], V[4]);
  std::swap(V[2], V[8]);
  std::swap(V[3], V[12]);
  std::swap(V[6], V[9]);
  std::swap(V[7], V[13]);
  std::swap(V[11], V[14]);
}

auto Mat4::Transposed() const -> Mat4 {
  Mat4 ret = *this;
  ret.Transpose();
  return ret;
}

auto Mat4::Determinant() const -> float {
  float minor00 = minor(*this, 0, 0);
  float minor01 = minor(*this, 0, 1);
  float minor02 = minor(*this, 0, 2);
  float minor03 = minor(*this, 0, 3);
  float det = V[0] * minor00 - V[4] * minor01 + V[8] * minor02 -
              V[12] * minor03;
  return det;
}

auto Mat4::Adjugate() const -> Mat4 {
  Mat4 ret;
  for (unsigned i = 0; i < Mat4::DIMSQ; ++i) {
    unsigned row = i % Mat4::DIM;
    unsigned col = i / Mat4::DIM;
    float sign = (row + col) % 2 == 0 ? 1.0F : -1.0F;
    ret.V[i] = sign * minor(*this, row, col);
  }
  return ret.Transposed();
}

void Mat4::Invert() {
  float det = Determinant();
  if (!Math::IsNearlyZero(det)) {
    *this = Adjugate() * (1.0F / det);
  }
  // TODO: Maybe generate a warning here?
}

auto Mat4::Inverse() const -> Mat4 {
  Mat4 ret = *this;
  ret.Invert();
  return ret;
}

auto operator==(Mat4 const& l, Mat4 const& r) -> bool {
  for (unsigned i = 0; i < Mat4::DIMSQ; ++i) {
    if (!Math::IsNearlyEqual(l.V[i], r.V[i])) {
      return false;
    }
  }
  return true;
}

auto operator+(Mat4 const& l, Mat4 const& r) -> Mat4 {
  Mat4 ret = l;
  for (unsigned i = 0; i < Mat4::DIMSQ; ++i) {
    ret.V[i] = l.V[i] + r.V[i];
  }
  return ret;
}

auto operator*(Mat4 const& m, float s) -> Mat4 {
  Mat4 ret = m;
  for (unsigned i = 0; i < Mat4::DIMSQ; ++i) {
    ret.V[i] *= s;
  }
  return ret;
}

auto operator*(float s, Mat4 const& m) -> Mat4 {
  return m * s;
}

auto operator*(Mat4 const& l, Mat4 const& r) -> Mat4 {
  Mat4 ret;
  for (unsigned i = 0; i < Mat4::DIMSQ; ++i) {
    unsigned row = i % Mat4::DIM;
    unsigned col = i / Mat4::DIM;
    ret.V[i] = Vec4::Dot(l.Row(row), r.Column(col));
  }
  return ret;
}

auto operator*(Mat4 const& m, Vec4 const& v) -> Vec4 {
  return m.Transform(v);
}
