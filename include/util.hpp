#pragma once

#include <string>
#include <fstream>
#include <iterator>

namespace springine {
inline auto file_to_string(const std::string& path) -> std::string {
  std::ifstream file(path);
  if (!file.is_open()) {
    throw std::runtime_error("Could not open file: " + path);
  }
  return {std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>())};
}
} // namespace springine
