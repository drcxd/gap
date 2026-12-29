#include "Draw.hh"

#include <glad/gl.h>

#include <cassert>
#include <cstddef>

#include "IndexBuffer.hh"

namespace {
GLenum DrawModeToGLEnum(DrawMode mode) {
  GLenum ret = GL_INVALID_ENUM;
  switch (mode) {
    case DrawMode::Points:
      ret = GL_POINTS;
      break;
    case DrawMode::LineStrip:
      ret = GL_LINE_STRIP;
      break;
    case DrawMode::LineLoop:
      ret = GL_LINE_LOOP;
      break;
    case DrawMode::Lines:
      ret = GL_LINES;
      break;
    case DrawMode::Triangles:
      ret = GL_TRIANGLES;
      break;
    case DrawMode::TriangleStrip:
      ret = GL_TRIANGLE_STRIP;
      break;
    case DrawMode::TriangleFan:
      ret = GL_TRIANGLE_FAN;
      break;
#pragma GCC diagnostic push
#ifdef __clang__
#pragma GCC diagnostic ignored "-Wcovered-switch-default"
#endif
#pragma GCC diagnostic ignored "-Wunreachable-code"
    default:
      assert(false);
      break;
#pragma GCC diagnostic pop
  }
  return ret;
}
}  // namespace

void Draw(int vertex_count, DrawMode mode) {
  glDrawArrays(DrawModeToGLEnum(mode), 0, vertex_count);
}

void DrawInstanced(int vertex_count,
                   DrawMode mode,
                   int instance_count) {
  glDrawArraysInstanced(DrawModeToGLEnum(mode), 0, vertex_count,
                        instance_count);
}

void Draw(IndexBuffer const& index_buffer, DrawMode mode) {
  unsigned handle = index_buffer.Handle();
  unsigned indices_count = index_buffer.Count();

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, handle);
  glDrawElements(DrawModeToGLEnum(mode),
                 static_cast<GLsizei>(indices_count), GL_UNSIGNED_INT,
                 NULL);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void DrawInstanced(IndexBuffer const& index_buffer,
                   DrawMode mode,
                   int instance_count) {
  unsigned handle = index_buffer.Handle();
  unsigned indices_count = index_buffer.Count();
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, handle);
  glDrawElementsInstanced(DrawModeToGLEnum(mode),
                          static_cast<GLsizei>(indices_count),
                          GL_UNSIGNED_INT, NULL, instance_count);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}
