#pragma once

#include <vector>

template <typename T>
class Uniform {
 public:
  Uniform() = delete;
  ~Uniform() = delete;
  Uniform(Uniform const&) = delete;
  auto operator=(Uniform const&) -> Uniform& = delete;

  static void Set(int slot, T const& value);
  static void Set(int slot, T const* data, int length);
  static void Set(int slot, std::vector<T> const& data);
};
