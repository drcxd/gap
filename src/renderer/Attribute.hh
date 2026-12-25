#pragma once

#include <vector>

template <typename T>
class Attribute {
public:
  Attribute();
  ~Attribute();
  Attribute(Attribute const&) = delete;
  auto operator=(Attribute const&) = delete;

  void SetAttributePointer(unsigned slot);
  void Set(T* input, unsigned len);
  void Set(std::vector<T>& input);

  void BindTo(unsigned slot);
  void UnbindFrom(unsigned slot);

  auto Count() const -> unsigned;
  auto Handle() const -> unsigned;
protected:
  unsigned _handle;
  unsigned _count;
};
