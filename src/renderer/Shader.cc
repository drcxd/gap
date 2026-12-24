#include "Shader.hh"

#include <glad/gl.h>

Shader::Shader() {
  _handle = glCreateProgram();
}

Shader::Shader(std::string const& vertex,
               std::string const& fragment) {
  _handle = glCreateProgram();
  Load(vertex, fragment);
}

Shader::~Shader() {
  glDeleteProgram(_handle);
}
