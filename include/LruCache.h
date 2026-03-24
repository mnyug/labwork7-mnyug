#pragma once

#include <chrono>
#include <list>
#include <optional>
#include <vector>
#include <unordered_map>
#include <shared_mutex>
#include "structs.h"
#include "Logger.h"

using Clock     = std::chrono::steady_clock;
using TimePoint = std::chrono::time_point<Clock>;

struct Cache {
  std::vector<Route>           routes;
  std::list<HashKey>::iterator it;
  TimePoint                    inserted_at; 
};

class LruCache {
public:

  LruCache(Logger& logg);
  std::optional<std::vector<Route>> Get(const HashKey& key);

  void Put(const HashKey& key, std::vector<Route>& routes);

private:
  bool IsExpired(auto now, auto it) {
    return now - it->second.inserted_at > std::chrono::minutes(TIME_TO_LIVE);
  }

  void EvictOldest() {
    auto last_key = lru_list_.back();
    cache_.erase(last_key);
    lru_list_.pop_back();
  }

  std::shared_mutex mtx_;
  static constexpr size_t MAX_SIZE = 50;
  static constexpr size_t TIME_TO_LIVE = 55;
  std::list<HashKey> lru_list_;
  std::unordered_map<HashKey, Cache, std::hash<HashKey>> cache_;

  Logger& logg_;



};