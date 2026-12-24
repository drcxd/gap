#pragma once

#include <vector>

// A buffer of indices into the vertex array
class IndexBuffer {
 public:
  IndexBuffer();
  ~IndexBuffer();
  IndexBuffer(IndexBuffer const&) = delete;
  auto operator=(IndexBuffer const&) -> IndexBuffer& = delete;

  auto Count() const -> unsigned { return _count; }
  auto Handle() const -> unsigned { return _handle; }

  void Set(unsigned const* data, unsigned length);
  void Set(std::vector<unsigned> const& data);

 private:
  unsigned _count = 0;
  unsigned _handle = 0;
};
