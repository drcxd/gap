#pragma once

class Texture {
 public:
  Texture();
  Texture(char const* path);
  ~Texture();
  Texture(Texture const&) = delete;
  auto operator=(Texture const&) -> Texture& = delete;

  void Load(char const* path);
  void Set(int uniform_index, int texture_index);
  void Unset(int texture_index);
  auto Handle() const -> unsigned { return _handle; }

 private:
  int _width = 0;
  int _height = 0;
  int _channels = 0;
  unsigned _handle = 0;
};
