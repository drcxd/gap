#pragma once

#include "Vec3.hh"
#include "Quat.hh"
#include "Mat4.hh"

struct Transform {
  Vec3 Position;
  Quat Rotation;
  Vec3 Scale;

  Transform() : Scale(Vec3(1, 1, 1)) {}

  Transform(Vec3 const& position,
            Quat const& rotation,
            Vec3 const& scale)
      : Position(position), Rotation(rotation), Scale(scale) {}

  explicit Transform(Mat4 const& m);

  auto Combine(Transform const& that) const -> Transform;
  auto Inverse() const -> Transform;
  auto Mix(Transform const& that, float t) const -> Transform;
  auto ToMat4() const -> Mat4;
  auto TransformPoint(Vec3 const& p) const -> Vec3;
  auto TransformVector(Vec3 const& p) const -> Vec3;
};
