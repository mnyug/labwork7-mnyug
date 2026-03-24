#include "RoutesFinder.h"
#include "Logger.h"
#include "Api.h"
#include "Parser.h"
#include "structs.h"
#include <expected>
#include <vector>
#include <string>
#include <thread>
#include <future>
#include <iostream>
#include <exception>
#include <cstdlib>

using expected = std::expected<std::vector<Route>, std::string>;

RoutesFinder::RoutesFinder(const std::string& date_there, const std::string& date_back, LruCache& cache, Logger& log) 
  : arrival_date_  (date_there),
    departure_date_(date_back),
    cache_         (cache),
    logg_(log) {}

  void RoutesFinder::Run() {
    HashKey get_there{std::getenv("FROM_CITY"), std::getenv("TO_CITY"), arrival_date_};
    HashKey get_back {std::getenv("TO_CITY"), std::getenv("FROM_CITY"), departure_date_};

    std::promise<expected> promise_routes_there;
    std::promise<expected> promise_routes_back;

    std::future<expected> future_there = promise_routes_there.get_future();
    std::future<expected>  future_back  = promise_routes_back.get_future();

    std::thread th1 = FetchRoute(get_there, promise_routes_there);
    std::thread th2 = FetchRoute(get_back, promise_routes_back);

    auto result_there = future_there.get(); // expected<vector<Route>, string>
    if (!result_there) logg_.Error(result_there.error());

    auto result_back = future_back.get();   // expected<vector<Route>, string>
    if (!result_back) logg_.Error(result_back.error());

    th1.join();
    th2.join();

    if (result_there) Print(result_there.value());
    if (result_back)  Print(result_back.value());

  }

expected RoutesFinder::GetWithCache(const HashKey& key) {
  try {
    auto cached = cache_.Get(key);
      if (cached.has_value()) { // проверка есть ли в кеше данные
        return cached.value();
      }

      Api api(key.date, key.from, key.to);
      auto response = api.Get();
      if (!response) return std::unexpected(response.error());
      Parser parser(response.value());

      auto routes = parser.ParseFor();
      cache_.Put(key, routes);
      
      return routes;

      } catch (std::exception& e) {
        return std::unexpected(e.what());
      }
      
    }

void RoutesFinder::Print(std::vector<Route>& routes) {
    int i = 1;
    for (auto& route : routes) {
      std::cout << "[" << i++ << "] "
                << route.departure.substr(11, 5) << " -> "
                << route.arrival.substr(11, 5) << "\n";

      for (auto& leg : route.legs) {
        std::cout << "    " << leg.from << " -> " << leg.to << " (" << leg.transport_type << ")\n";
      }
      std::cout << "\n";
    }
  }

std::thread RoutesFinder::FetchRoute(const HashKey& key, std::promise<expected>& promise) {
  std::thread th;
    th = std::thread([&]() { promise.set_value(GetWithCache(key)); } );
    return th;
}