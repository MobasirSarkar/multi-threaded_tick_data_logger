#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "../include/writer.hpp"
#include "../include/tick.hpp"
#include "../include/utils.hpp"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <ios>
#include <iostream>

static std::filesystem::path getDataDirectory() {
  const char *userProfile = std::getenv("USERPROFILE");
  if (userProfile && *userProfile) {
    return std::filesystem::path(userProfile) / "dev" / "cpp-data-logger";
  }
  const char *home = std::getenv("HOME");
  if (home && *home) {
    return std::filesystem::path(home) / "dev" / "cpp-data-logger";
  }
  return std::filesystem::current_path() / "data";
}

std::filesystem::path getLogFilePath() {
  return getDataDirectory() / "data.log";
}

std::filesystem::path getJsonFilePath() {
  return getDataDirectory() / "data.json";
}

TickFileWriter::TickFileWriter(const std::filesystem::path &path, size_t bufferSize)
    : buffer_(bufferSize) {
  if (!path.parent_path().empty()) {
    std::filesystem::create_directories(path.parent_path());
  }
  file_.rdbuf()->pubsetbuf(buffer_.data(), buffer_.size());
  file_.open(path, std::ios::out | std::ios::trunc);
}

TickFileWriter::~TickFileWriter() {
  if (file_.is_open()) {
    file_.flush();
    file_.close();
  }
}

void TickFileWriter::write(std::string_view data) {
  file_.write(data.data(), data.size());
}

void TickFileWriter::flush() {
  file_.flush();
}
