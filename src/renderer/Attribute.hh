#pragma once

#include <vector>

template <typename T>
class Attribute {
public:
  Attribute();
  ~Attribute();
  Attribute(Attribute const&) = delete;
  auto operator=(Attribute const&) = delete;

  void Set(T const* input, unsigned len);
  void Set(std::vector<T> const& input);

  void BindTo(unsigned slot);
  void UnbindFrom(unsigned slot);

  auto Count() const -> unsigned;
  auto Handle() const -> unsigned;
protected:
  unsigned _handle;
  unsigned _count;
  void SetAttributePointer(unsigned slot);
};
