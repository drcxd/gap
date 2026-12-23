#include "Quat.hh"

#include <algorithm>
#include <cmath>

#include "Math.hh"

auto operator+(Quat const& a, Quat const& b) -> Quat {
  return {a.X + b.X, a.Y + b.Y, a.Z + b.Z, a.W + b.W};
}

auto operator-(Quat const& a, Quat const& b) -> Quat {
  return {a.X - b.X, a.Y - b.Y, a.Z - b.Z, a.W - b.W};
}

auto operator*(Quat const& a, float b) -> Quat {
  return {a.X * b, a.Y * b, a.Z * b, a.W * b};
}

auto operator*(float b, Quat const& a) -> Quat {
  return a * b;
}

auto operator-(Quat const& q) -> Quat {
  return q * -1.0F;
}

auto operator^(Quat const& q, float f) -> Quat {
  Vec3 axis = q.Axis();
  if (axis.IsNearlyZero()) {
    return {};
  }
  float angle = q.Angle();
  float half_cos = std::cosf(f * angle * 0.5F);
  float half_sin = std::sinf(f * angle * 0.5F);

  return {axis.X * half_sin, axis.Y * half_sin, axis.Z * half_sin,
          half_cos};
}

auto operator==(Quat const& a, Quat const& b) -> bool {
  return Math::IsNearlyEqual(a.X, b.X) &&
    Math::IsNearlyEqual(a.Y, b.Y) &&
    Math::IsNearlyEqual(a.Z, b.Z) &&
    Math::IsNearlyEqual(a.W, b.W);
}

auto operator*(Quat const& a, Quat const& b) -> Quat {
  // Another possible implementation. May be less performant.

  // Quat q;
  // q.W = b.Scalar() * a.Scalar() - Vec3::Dot(b.Vector(), a.Vector());
  // Vec3 v = a.Vector() * b.Scalar() + b.Vector() * a.Scalar() +
  //          Vec3::Cross(b.Vector(), a.Vector());
  // q.X = v.X;
  // q.Y = v.Y;
  // q.Z = v.Z;
  // return q;

  return {b.X * a.W + b.Y * a.Z - b.Z * a.Y + b.W * a.X,
          -b.X * a.Z + b.Y * a.W + b.Z * a.X + b.W * a.Y,
          b.X * a.Y - b.Y * a.X + b.Z * a.W + b.W * a.Z,
          -b.X * a.X - b.Y * a.Y - b.Z * a.Z + b.W * a.W};
}

auto operator*(Quat const& q, Vec3 const& v) -> Vec3 {
  // v' is a quaternion where its vector part is normalized v, and the
  // scalar part is 0.

  // The rotated vector is the vector part of q * v' * q-1. This is
  // further reduced to the following process.
  return q.Vector() * 2.0F * Vec3::Dot(q.Vector(), v) +
         v * (q.Scalar() * q.Scalar() -
              Vec3::Dot(q.Vector(), q.Vector())) +
         Vec3::Cross(q.Vector(), v) * 2.0F * q.Scalar();
}

Quat::Quat(Mat4 const& m) {
  Vec3 up = m.Up().Normalized();
  Vec3 forward = m.Forward().Normalized();
  Vec3 right = Vec3::Cross(up, forward);
  up = Vec3::Cross(forward, right);
  // TODO: Use a solution that does not depends on LookRotation
  *this = LookRotation(forward, up);
}

Quat::Quat(Vec3 axis, float angle) {
  if (axis.IsNearlyZero()) {
    return;
  }
  axis.Normalize();
  float s = std::sinf(angle * 0.5F);
  X = axis.X * s;
  Y = axis.Y * s;
  Z = axis.Z * s;
  W = std::cosf(angle * 0.5f);
}

auto Quat::Axis() const -> Vec3 {
  return Vec3{X, Y, Z}.Normalized();
}

auto Quat::Angle() const -> float {
  return 2.0F * std::acosf(std::clamp(W, -1.0F, 1.0F));
}

auto Quat::FromTo(Vec3 const& from, Vec3 const& to) -> Quat {
  Vec3 f = from.Normalized();
  Vec3 t = to.Normalized();
  if (f == t || f.IsNearlyZero() || t.IsNearlyZero()) {
    // No rotation needed for the same vector or zero vector.
    return {};
  }
  else if (f == t * -1.0F) {
    // In this case, `f + t` produces zero vector. We have to handle
    // it separately. Because f and t are parallel, we simply need
    // rotate against any vector that is perpendicular to both by 180
    // degrees. To find that vector, we compute the cross product
    // between f and the one of the axis vector. We choose the ones
    // that is least parallel to `f`.
    Vec3 ortho = Vec3::XAxis();
    if (std::fabsf(f.Y) < std::fabsf(f.X)) {
      ortho = Vec3::YAxis();
    }
    if (std::fabsf(f.Z) < std::fabsf(f.Y) &&
        std::fabsf(f.Z) < std::fabsf(f.X)) {
      ortho = Vec3::ZAxis();
    }
    Vec3 axis = Vec3::Cross(f, ortho).Normalized();
    return Quat{axis.X, axis.Y, axis.Z, 0};
  }
  Vec3 half = (f + t).Normalized();
  // The cross product produces the actual rotation axis times
  // sin(theta/2). Check the formula for cross and dot product.
  Vec3 axis = Vec3::Cross(f, half);
  return Quat{axis.X, axis.Y, axis.Z, Vec3::Dot(f, half)};
}

auto Quat::SameOrientation(Quat const& a, Quat const& b) -> bool {
  return a == b || a == -b;
}

auto Quat::Dot(Quat const& a, Quat const& b) -> float {
  return a.X * b.X + a.Y * b.Y + a.Z * b.Z + a.W * b.W;
}

auto Quat::Mix(Quat const& from, Quat const& to, float t) -> Quat {
  return from * (1.0F - t) + to * t;
}

auto Quat::Nlerp(Quat const& from, Quat const& to, float t) -> Quat {
  return (from + (to - from) * t).Normalized();
}

auto Quat::Slerp(Quat const& from, Quat const& to, float t)
  -> Quat {
  if (Math::IsNearlyEqual(Quat::Dot(from, to), 1.0F)) {
    return Nlerp(from, to, t);
  }
  // The rotation between `from` and `to`
  Quat delta = from.Inverse() * to;
  // Raise delta to power `t` is equivalent to reduce the angle of
  // rotation from `theta`` to `t*theta`. Then multiply it with `from`
  // to accumulate the rotation.
  return (from * (delta ^ t)).Normalized();
}

auto Quat::LookRotation(Vec3 const& direction, Vec3 const& up)
  -> Quat {
  // Find perpendicular basis vectors for the desired orientation
  Vec3 f = direction.Normalized();
  Vec3 u = up.Normalized();
  Vec3 r = Vec3::Cross(u, f).Normalized();
  u = Vec3::Cross(f, r);

  // First compute the rotation between two forward axes.
  Quat world_to_obj = Quat::FromTo(Vec3::Forward(), f);
  // obj_up is the up direction after the rotating the forward axis.
  Vec3 obj_up = world_to_obj * Vec3::Up();
  // Then find the rotation between obj_up and the desired up. We need
  // to handle the special case when obj_up and u are exact opposite
  // to each other. This requires this rotation against `f`. However,
  // `FromTo` may pick another axis.
  // An example: LookRotation({1, 0, 0}, {0, -1, 0}).
  Quat u2u = obj_up == u * -1.0F ? Quat(f.X, f.Y, f.Z, 0)
                                 : Quat::FromTo(obj_up, u);
  // Obtain the final result by combining the two rotation.
  Quat result = world_to_obj * u2u;

  return result.Normalized();
}


auto Quat::LengthSquare() const -> float {
  return Quat::Dot(*this, *this);
}

auto Quat::Length() const -> float {
  return std::sqrtf(LengthSquare());
}

auto Quat::IsNearlyZero() const -> bool {
  return Math::IsNearlyZero(X) && Math::IsNearlyZero(Y) &&
         Math::IsNearlyZero(Z) && Math::IsNearlyZero(W);
}

void Quat::Normalize() {
  if (IsNearlyZero()) {
    *this = Quat{};
    return;
  }
  float inv = 1.0F / Length();
  X *= inv;
  Y *= inv;
  Z *= inv;
  W *= inv;
}

auto Quat::Normalized() const -> Quat {
  Quat q = *this;
  q.Normalize();
  return q;
}

auto Quat::Conjugate() const -> Quat {
  return {-X, -Y, -Z, W};
}

void Quat::Invert() {
  if (IsNearlyZero()) {
    *this = Quat{};
    return;
  }
  float inv = 1.0F / LengthSquare();
  X = -X * inv;
  Y = -Y * inv;
  Z = -Z * inv;
  W = W * inv;
}

auto Quat::Inverse() const -> Quat {
  Quat q = *this;
  q.Invert();
  return q;
}

auto Quat::ToMat4() const -> Mat4 {
  Vec3 r = *this * Vec3::Right();
  Vec3 u = *this * Vec3::Up();
  Vec3 f = *this * Vec3::Forward();
  return {r.X, r.Y, r.Z, 0,
          u.X, u.Y, u.Z, 0,
          f.X, f.Y, f.Z, 0,
          0,   0,   0,   1};
}
