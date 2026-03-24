#pragma once

#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <vector>
#include "structs.h"

using json = nlohmann::json;

class Parser {
public:
  Parser(const cpr::Response& response);

  std::vector<Route> ParseFor();

private:
  json data_;
  std::vector<Route> routes_;
};