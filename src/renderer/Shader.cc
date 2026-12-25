#include "Shader.hh"

#include <fstream>
#include <sstream>
#include <iostream>

#include <glad/gl.h>

using GLstring = std::basic_string<GLchar>;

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

auto Shader::readFile(std::string const& path) -> std::string {
  std::ifstream file;
  std::stringstream contents;
  file.open(path);
  if (file.good()) {
    contents << file.rdbuf();
    file.close();
  }
  else {
    std::cerr << "Failed to open file: " << path << "\n";
  }
  return contents.str();
}

auto Shader::compileVertexShader(std::string const& vertex)
    -> unsigned {
  return compileShader(vertex, true);
}

auto Shader::compileFragmentShader(std::string const& fragment)
    -> unsigned {
  return compileShader(fragment, false);
}

auto Shader::compileShader(std::string const& source, bool vertex)
    -> unsigned {
  unsigned shader =
      glCreateShader(vertex ? GL_VERTEX_SHADER : GL_FRAGMENT_SHADER);
  if (shader != 0) {
    char const* c_source = source.c_str();
    glShaderSource(shader, 1, &c_source, nullptr);
    glCompileShader(shader);
    if (int success = 0;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success),
        !success) {
      char log[512] = {};
      glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
      std::cerr << "Shader compilation failed.\n" << log << "\n";
      glDeleteShader(shader);
      shader = 0;
    }
  }
  return shader;
}

auto Shader::linkShaders(unsigned vertex, unsigned fragment) -> bool {
  if (_handle == 0) {
    glDeleteShader(vertex);
    glDeleteShader(fragment);
    return false;
  }
  int success = 0;
  glAttachShader(_handle, vertex);
  glAttachShader(_handle, fragment);
  glLinkProgram(_handle);
  glGetProgramiv(_handle, GL_LINK_STATUS, &success);
  if (!success) {
    char log[512] = {};
    glGetProgramInfoLog(_handle, sizeof(log), nullptr, log);
    std::cerr << "ERROR: shader linking failed.\n" << log << "\n";
  }
  // NOTE: Must detach shader object before deleting it. See OpenGL
  // reference for `glAttachShader`.
  glDetachShader(_handle, vertex);
  glDetachShader(_handle, fragment);
  glDeleteShader(vertex);
  glDeleteShader(fragment);
  return !!success;
}

void Shader::populateAttributes() {
  _attributes.clear();
  int count = 0;
  glGetProgramiv(_handle, GL_ACTIVE_ATTRIBUTES, &count);

  int max_len = 0;
  glGetProgramiv(_handle, GL_ACTIVE_ATTRIBUTE_MAX_LENGTH, &max_len);
  GLstring name(static_cast<std::size_t>(max_len), 0);
  int length = 0;
  int size = 0;
  GLenum type = 0;
  for (int i = 0; i < count; ++i) {
    // The interface of OpenGL is really weird. `glGetProgramiv`
    // generates singed integer, while `glGetActiveAttrib` requires
    // unsigned integer. It is impossible to use these interfaces
    // without using a cast.
    glGetActiveAttrib(_handle, static_cast<GLuint>(i), max_len,
                      &length, &size, &type, name.data());
    int attrib = glGetAttribLocation(_handle, name.data());
    if (attrib >= 0) {
      _attributes[std::string(
          name.data(), static_cast<std::size_t>(length))] = attrib;
    }
  }
}

void Shader::populateUniforms() {
  _uniforms.clear();
  int count = 0;
  glGetProgramiv(_handle, GL_ACTIVE_UNIFORMS, &count);

  int max_len = 0;
  glGetProgramiv(_handle, GL_ACTIVE_UNIFORM_MAX_LENGTH, &max_len);
  GLstring name(static_cast<std::size_t>(max_len), 0);
  int length = 0;
  int size = 0;
  GLenum type = 0;
  for (int i = 0; i < count; ++i) {
    glGetActiveUniform(_handle, static_cast<GLuint>(i), max_len,
                       &length, &size, &type, name.data());
    int uniform = glGetUniformLocation(_handle, name.data());
    if (uniform >= 0) {
      std::string uniform_name(name.data(),
                               static_cast<std::size_t>(length));
      if (uniform_name.ends_with("[0]")) {
        uniform_name.erase(uniform_name.size() - 3);
        unsigned uniform_index = 0;
        while (true) {
          std::string element_name = uniform_name + "[" +
                                     std::to_string(uniform_index++) +
                                     "]";
          int uniform_location =
              glGetUniformLocation(_handle, element_name.data());
          if (uniform_location < 0) {
            break;
          }
          _uniforms[element_name] = uniform_location;
        }
      }
      _uniforms[uniform_name] = uniform;
    }
  }
}

void Shader::Load(std::string const& vertex,
                  std::string const& fragment) {
  std::ifstream f(vertex.c_str());
  bool vert_good = f.good();
  f.close();

  f = std::ifstream(fragment.c_str());
  bool frag_good = f.good();
  f.close();

  std::string v_source = vertex;
  if (vert_good) {
    v_source = readFile(vertex);
  }

  std::string f_source = fragment;
  if (frag_good) {
    f_source = readFile(fragment);
  }

  unsigned vert = compileVertexShader(v_source);
  unsigned frag = compileFragmentShader(f_source);
  if (vert != 0 && frag != 0) {
    if (linkShaders(vert, frag)) {
      populateAttributes();
      populateUniforms();
    }
    else {
      _attributes.clear();
      _uniforms.clear();
    }
  }
  else {
    if (vert != 0) {
      glDeleteShader(vert);
    }
    if (frag != 0) {
      glDeleteShader(frag);
    }
  }
}

void Shader::Bind() {
  glUseProgram(_handle);
}

void Shader::Unbind() {
  glUseProgram(0);
}

auto Shader::GetHandle() -> unsigned {
  return _handle;
}

auto Shader::GetAttribute(std::string const& name) -> int {
  if (auto it = _attributes.find(name); it != _attributes.end()) {
    return it->second;
  }
  std::cerr << "Bad attribute index: " << name << "\n";
  return -1;
}

auto Shader::GetUniform(std::string const& name) -> int {
  if (auto it = _uniforms.find(name); it != _uniforms.end()) {
    return it->second;
  }
  std::cerr << "Bad uniform index: " << name << "\n";
  return -1;
}
