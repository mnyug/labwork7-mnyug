#pragma once
#include <string>
#include <thread>
#include <future>
#include <iostream>
#include <chrono>
#include <expected>
#include "structs.h"
#include "LruCache.h"
#include "Api.h"
#include "Parser.h"



class RoutesFinder {
public:
  RoutesFinder(const std::string& date_there, const std::string& date_back, LruCache& cache, Logger& log);

  void Run();

private:
  std::expected<std::vector<Route>, std::string> GetWithCache(const HashKey& key);

  std::thread FetchRoute(const HashKey& key, std::promise<std::expected<std::vector<Route>, std::string>>& promise);

  void Print(std::vector<Route>& routes);

  std::string arrival_date_;
  std::string departure_date_;
  LruCache& cache_;
  Logger& logg_;
};
