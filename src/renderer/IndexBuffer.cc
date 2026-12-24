#include "IndexBuffer.hh"

#include <glad/gl.h>

IndexBuffer::IndexBuffer() {
  glGenBuffers(1, &_handle);
  _count = 0;
}

IndexBuffer::~IndexBuffer() {
  glDeleteBuffers(1, &_handle);
}

void IndexBuffer::Set(unsigned const* data, unsigned length) {
  _count = length;
  auto size = sizeof(unsigned);

  // NOTE: The sample code binds to GL_ELEMENT_ARRAY_BUFFER, but it is
  // part of the VAO state (see OpenGL 3.3 Core Profile specification
  // section 2.10), binding to it and later setting it to 0 may affect
  // the VAO state, and future draw calls. Binding to
  // GL_COPY_WRITE_BUFFER has no such issue.
  glBindBuffer(GL_COPY_WRITE_BUFFER, _handle);
  glBufferData(GL_COPY_WRITE_BUFFER,
               static_cast<GLsizeiptr>(size * _count), data,
               GL_STATIC_DRAW);
  glBindBuffer(GL_COPY_WRITE_BUFFER, 0);
}

void IndexBuffer::Set(std::vector<unsigned> const& data) {
  Set(data.data(), static_cast<unsigned>(data.size()));
}
