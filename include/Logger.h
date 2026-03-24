#pragma once
#include <iostream>
#include <chrono>
#include <format>
#include <string>

class Logger {
public:

  void Info(const std::string& inf) {
    auto timestamp = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());

    std::cout << timestamp << " | " << inf;
  }

  void Error(const std::string& err) {
    auto timestamp = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
    std::cout << timestamp << " | " << err << "\n";
  }

};