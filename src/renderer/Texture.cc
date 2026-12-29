#include "Texture.hh"

#include <glad/gl.h>
#include <iostream>
#include <stb/stb_image.h>

namespace {
auto IsValidTextureIndex(int texture_index) -> bool {
  GLint max_units = 0;
  glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &max_units);
  return 0 <= texture_index && texture_index < max_units;
}

auto CheckTextureIndex(int texture_index) -> bool {
  bool valid = IsValidTextureIndex(texture_index);
  if (!valid) {
    std::cerr << "Invalid texture index: " << texture_index
              << std::endl;
  }
  return valid;
}
}  // namespace

Texture::Texture() {
  glGenTextures(1, &_handle);
}

Texture::Texture(char const* path) {
  glGenTextures(1, &_handle);
  Load(path);
}

Texture::~Texture() {
  glDeleteTextures(1, &_handle);
}

void Texture::Load(char const* path) {
  if (path != nullptr) {
    // NOTE: Use local variables so that when `stbi_load` fails, no
    // inconsistent states are stored in the object.
    int width, height, channels;
    unsigned char* data =
        stbi_load(path, &width, &height, &channels, 4);
    if (data) {
      _width = width;
      _height = height;
      _channels = 4;
      glBindTexture(GL_TEXTURE_2D, _handle);
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, _width, _height, 0,
                   GL_RGBA, GL_UNSIGNED_BYTE, data);
      glGenerateMipmap(GL_TEXTURE_2D);
      stbi_image_free(data);

      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                      GL_NEAREST_MIPMAP_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER,
                      GL_LINEAR);

      glBindTexture(GL_TEXTURE_2D, 0);
    }
    else {
      std::cerr << "Load " << path
                << " failed: " << stbi_failure_reason() << std::endl;
    }
  }
  else {
    std::cerr << "Invalid input: Texture::Load\n";
  }
}

void Texture::Set(int uniform_index, int texture_index) {
  if (uniform_index < 0) {
    std::cerr << "Invalid uniform index: " << uniform_index
              << std::endl;
    return;
  }
  if (CheckTextureIndex(texture_index)) {
    glActiveTexture(static_cast<GLenum>(GL_TEXTURE0 + texture_index));
    glBindTexture(GL_TEXTURE_2D, _handle);
    glUniform1i(uniform_index, texture_index);
  }
}

void Texture::Unset(int texture_index) {
  if (CheckTextureIndex(texture_index)) {
    glActiveTexture(static_cast<GLenum>(GL_TEXTURE0 + texture_index));
    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE0);
  }
}
