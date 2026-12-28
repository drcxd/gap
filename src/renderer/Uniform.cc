#include "Uniform.hh"

#include "glad/gl.h"

#include <type_traits>

#include <math/Vec4.hh>
#include <math/Vec3.hh>
#include <math/Vec2.hh>
#include <math/Quat.hh>
#include <math/Mat4.hh>

template <typename T>
void Uniform<T>::Set(int slot, T const& value) {
  Set(slot, &value, 1);
}

template <typename T>
void Uniform<T>::Set(int slot, std::vector<T> const& data) {
  Set(slot, data.data(), static_cast<int>(data.size()));
}

template <typename T>
void Uniform<T>::Set(int slot, T const* data, int length) {
  if constexpr (std::is_same_v<T, int>) {
    glUniform1iv(slot, length, data);
  }
  else if constexpr (std::is_same_v<T, IVec4>) {
    static_assert(sizeof(IVec4) == 4 * sizeof(int) &&
                  std::is_standard_layout_v<IVec4>);
    glUniform4iv(slot, length, reinterpret_cast<int const*>(data));
  }
  else if constexpr (std::is_same_v<T, IVec2>) {
    static_assert(sizeof(IVec2) == 2 * sizeof(int) &&
                  std::is_standard_layout_v<IVec2>);
    glUniform2iv(slot, length, reinterpret_cast<int const*>(data));
  }
  else if constexpr (std::is_same_v<T, float>) {
    glUniform1fv(slot, length, data);
  }
  else if constexpr (std::is_same_v<T, Vec2>) {
    static_assert(sizeof(Vec2) == 2 * sizeof(float) &&
                  std::is_standard_layout_v<Vec2>);
    glUniform2fv(slot, length, reinterpret_cast<float const*>(data));
  }
  else if constexpr (std::is_same_v<T, Vec3>) {
    static_assert(sizeof(Vec3) == 3 * sizeof(float) &&
                  std::is_standard_layout_v<Vec3>);
    glUniform3fv(slot, length, reinterpret_cast<float const*>(data));
  }
  else if constexpr (std::is_same_v<T, Vec4>) {
    static_assert(sizeof(Vec4) == 4 * sizeof(float) &&
                  std::is_standard_layout_v<Vec4>);
    glUniform4fv(slot, length, reinterpret_cast<float const*>(data));
  }
  else if constexpr (std::is_same_v<T, Quat>) {
    static_assert(sizeof(Quat) == 4 * sizeof(float) &&
                  std::is_standard_layout_v<Quat>);
    glUniform4fv(slot, length, reinterpret_cast<float const*>(data));
  }
  else if constexpr (std::is_same_v<T, Mat4>) {
    static_assert(sizeof(Mat4) == 16 * sizeof(float) &&
                  std::is_standard_layout_v<Mat4>);
    glUniformMatrix4fv(slot, length, GL_FALSE,
                       reinterpret_cast<float const*>(data));
  }
  else {
    static_assert(!std::is_same_v<T, T>, "Unsupported uniform type!");
  }
}

template class Uniform<int>;
template class Uniform<IVec4>;
template class Uniform<IVec2>;
template class Uniform<float>;
template class Uniform<Vec2>;
template class Uniform<Vec3>;
template class Uniform<Vec4>;
template class Uniform<Quat>;
template class Uniform<Mat4>;
