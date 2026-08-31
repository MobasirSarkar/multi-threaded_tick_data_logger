#pragma once

#include "tick.hpp"
#include <filesystem>
#include <fstream>
#include <string_view>
#include <vector>

class TickFileWriter {
private:
  std::ofstream file_;
  std::vector<char> buffer_;

public:
  explicit TickFileWriter(const std::filesystem::path &path, size_t bufferSize = 1024 * 1024);
  ~TickFileWriter();

  void write(std::string_view data);
  void flush();
};

std::filesystem::path getLogFilePath();
std::filesystem::path getJsonFilePath();
