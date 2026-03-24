#pragma once

#include <string>
#include <expected>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include "Logger.h"


class Api {
public:
  Api(std::string date, std::string from, std::string to);

  std::expected<cpr::Response, std::string> Get();

private:
  std::string date_;
  std::string from_;
  std::string to_;
  std::string api_key_;
};