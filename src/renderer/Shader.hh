#pragma once

#include <map>
#include <string>

class Shader {
 public:
  Shader();
  Shader(std::string const& vertex, std::string const& fragment);
  ~Shader();
  Shader(Shader const&) = delete;
  auto operator=(Shader const&) = delete;

  void Load(std::string const& vertex, std::string const& fragment);
  void Bind();
  void Unbind();

  auto GetAttribute(std::string const& name) -> int;
  auto GetUniform(std::string const& name) -> int;
  auto GetHandle() -> unsigned;

 private:
  std::map<std::string, int> _attributes;
  std::map<std::string, int> _uniforms;
  unsigned _handle = 0;
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-private-field"
  unsigned _padding = 0;  // unused padding
#pragma GCC diagnostic pop

  auto readFile(std::string const& path) -> std::string;
  auto compileShader(std::string const& source, bool vertex)
      -> unsigned;
  auto compileVertexShader(std::string const& vertex) -> unsigned;
  auto compileFragmentShader(std::string const& fragment) -> unsigned;
  auto linkShaders(unsigned vertex, unsigned fragment) -> bool;

  void populateAttributes();
  void populateUniforms();
};
