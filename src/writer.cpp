#include "../include/tick.hpp"
#include "../include/utils.hpp"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <ios>
#include <iostream>

std::filesystem::path FILE_PATH =
    std::filesystem::path(std::getenv("HOME")) / "dev/cpp-data-logger/data.log";

std::filesystem::path FILE_PATH_JSON =
    std::filesystem::path(std::getenv("HOME")) /
    "dev/cpp-data-logger/data.json";

int writeTick(Tick &t) {
  if (!FILE_PATH.parent_path().empty()) {
    std::filesystem::create_directories(FILE_PATH.parent_path());
  }

  std::fstream file(FILE_PATH, std::ios::app);
  if (!file) {
    std::cerr << "Error: cannot create file at: " << FILE_PATH << "\n";
    return 1;
  }
  file << formatTick(t) << "\n";
  return 0;
};

int writeTickJson(Tick &t) {
  if (!FILE_PATH_JSON.parent_path().empty()) {
    std::filesystem::create_directories(FILE_PATH_JSON.parent_path());
  }

  std::fstream file(FILE_PATH_JSON, std::ios::app);
  if (!file) {
    std::cerr << "Error: cannot create json file at: " << FILE_PATH_JSON
              << "\n";
    return 1;
  }
  file << formatTickJson(t) << "\n";
  return 0;
};
