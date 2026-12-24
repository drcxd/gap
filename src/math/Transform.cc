#include "Transform.hh"

#include "Math.hh"

namespace {
[[nodiscard]] auto transformInternal(Transform const& t,
                                     Vec3 const& p,
                                     bool is_vector) -> Vec3 {
  Vec3 ret;
  ret = t.Rotation * (t.Scale * p);
  if (!is_vector) {
    ret = t.Position + ret;
  }
  return ret;
}
}  // namespace

// TODO: This function has the flaw that it may not construct valid
// basis system. May switch to another method later.
Transform::Transform(Mat4 const& m) {
  Position = Vec3(m.V[12], m.V[13], m.V[14]);
  Rotation = Quat{m}.Normalized();
  Mat4 rot_scale = {m.V[0], m.V[1], m.V[2],  0,
                    m.V[4], m.V[5], m.V[6],  0,
                    m.V[8], m.V[9], m.V[10], 0,
                    0,      0,      0,       1};
  Mat4 inv_rot = Rotation.Inverse().ToMat4();
  Mat4 scale_skew = inv_rot * rot_scale;

  // NOTE: The scale is lossy. For a more accurate implementation,
  // see:
  // https://research.cs.wisc.edu/graphics/Courses/838-s2002/Papers/polar-decomp.pdf
  Scale = Vec3{scale_skew.V[0], scale_skew.V[5], scale_skew.V[10]};
}

auto Transform::Combine(Transform const& that) const -> Transform {
  Transform ret;
  ret.Scale = Scale * that.Scale;
  // NOTE: quaternion rotation is implemented in left-to-right
  // order. See Quat.hh and Quat.cc.
  ret.Rotation = (that.Rotation * Rotation).Normalized();
  // Scale first, rotate second, and translate last.
  ret.Position = Rotation * (Scale * that.Position);
  ret.Position = Position + ret.Position;
  return ret;
}

auto Transform::Inverse() const -> Transform {
  Transform inv;

  inv.Rotation = Rotation.Inverse();

  inv.Scale.X = Math::IsNearlyZero(Scale.X) ? 0.0F : 1.0F / Scale.X;
  inv.Scale.Y = Math::IsNearlyZero(Scale.Y) ? 0.0F : 1.0F / Scale.Y;
  inv.Scale.Z = Math::IsNearlyZero(Scale.Z) ? 0.0F : 1.0F / Scale.Z;

  Vec3 inv_trans = Position * -1.0F;
  inv.Position = inv.Rotation * (inv.Scale * inv_trans);
  return inv;
}

auto Transform::Mix(Transform const& that, float t) const
    -> Transform {
  Quat that_rot = that.Rotation;
  if (Quat::Dot(Rotation, that_rot) < 0.0F) {
    that_rot = -that_rot;
  }
  return {Vec3::Lerp(Position, that.Position, t),
          Quat::Nlerp(Rotation, that_rot, t),
          Vec3::Lerp(Scale, that.Scale, t)};
}

auto Transform::ToMat4() const -> Mat4 {
  Vec3 x = Rotation * Vec3::XAxis();
  Vec3 y = Rotation * Vec3::YAxis();
  Vec3 z = Rotation * Vec3::ZAxis();

  x = x * Scale.X;
  y = y * Scale.Y;
  z = z * Scale.Z;

  Vec3 p = Position;

  return {
      x.X, x.Y, x.Z, 0,  // X basis & scale
      y.X, y.Y, y.Z, 0,  // Y basis & scale
      z.X, z.Y, z.Z, 0,  // Z basis & scale
      p.X, p.Y, p.Z, 1   // Position
  };
}

auto Transform::TransformPoint(Vec3 const& p) const -> Vec3 {
  return transformInternal(*this, p, false);
}

auto Transform::TransformVector(Vec3 const& p) const -> Vec3 {
  return transformInternal(*this, p, true);
}
