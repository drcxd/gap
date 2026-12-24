#include "Attribute.hh"

#include "glad/gl.h"

#include <math/Vec2.hh>
#include <math/Vec3.hh>
#include <math/Vec4.hh>

template<typename T>
Attribute<T>::Attribute() {
  glGenBuffers(1, &_handle);
  _count = 0;
}

template<typename T>
Attribute<T>::~Attribute() {
  glDeleteBuffers(1, &_handle);
}

template<typename T>
auto Attribute<T>::Count() const -> unsigned {
  return _count;
}

template<typename T>
auto Attribute<T>::Handle() const -> unsigned {
  return _handle;
}

template<typename T>
void Attribute<T>::Set(T const* input, unsigned len) {
  _count = len;
  auto size = sizeof(T);

  glBindBuffer(GL_ARRAY_BUFFER, _handle);
  glBufferData(GL_ARRAY_BUFFER,
               static_cast<GLsizeiptr>(size * _count), input,
               GL_STREAM_DRAW);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
}

template<typename T>
void Attribute<T>::Set(std::vector<T> const& input) {
  Set(input.data(), static_cast<unsigned>(input.size()));
}

template <>
void Attribute<int>::SetAttributePointer(unsigned slot) {
  glVertexAttribIPointer(slot, 1, GL_INT, 0, nullptr);
}

template <>
void Attribute<IVec4>::SetAttributePointer(unsigned slot) {
  glVertexAttribIPointer(slot, 4, GL_INT, 0, nullptr);
}

template <>
void Attribute<float>::SetAttributePointer(unsigned slot) {
  glVertexAttribPointer(slot, 1, GL_FLOAT, GL_FALSE, 0, nullptr);
}

template <>
void Attribute<Vec2>::SetAttributePointer(unsigned slot) {
  glVertexAttribPointer(slot, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
}

template <>
void Attribute<Vec3>::SetAttributePointer(unsigned slot) {
  glVertexAttribPointer(slot, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
}

template <>
void Attribute<Vec4>::SetAttributePointer(unsigned slot) {
  glVertexAttribPointer(slot, 4, GL_FLOAT, GL_FALSE, 0, nullptr);
}

template <typename T>
void Attribute<T>::BindTo(unsigned slot) {
  glBindBuffer(GL_ARRAY_BUFFER, _handle);
  glEnableVertexAttribArray(slot);
  SetAttributePointer(slot);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
}

template <typename T>
void Attribute<T>::UnbindFrom(unsigned slot) {
  glDisableVertexAttribArray(slot);
}

template class Attribute<int>;
template class Attribute<float>;
template class Attribute<Vec2>;
template class Attribute<Vec3>;
template class Attribute<Vec4>;
template class Attribute<IVec4>;
