#pragma once

#include <map>
#include <string>

class Shader {
  Shader();
  Shader(std::string const& vertex, std::string const& fragment);
  ~Shader();
  Shader(Shader const&) = delete;
  auto operator=(Shader const&) = delete;

  void Load(std::string const& vertex, std::string const& fragment);
  void Bind();
  void Unbind();

  auto GetAttribute(std::string const& name) -> unsigned;
  auto GetUniform(std::string const& name) -> unsigned;
  auto GetHandle() -> unsigned;
 private:
  unsigned _handle = 0;
  std::map<std::string, unsigned> _attributes;
  std::map<std::string, unsigned> _uniforms;

  auto readFile(std::string const& path) -> std::string;
  auto compileVertexShader(std::string const& vertex) -> unsigned;
  auto compileFragmentShader(std::string const& vertex) -> unsigned;
  auto linkShaders(unsigned vertex, unsigned fragment) -> bool;

  void populateAttributes();
  void populateUniforms();
};
