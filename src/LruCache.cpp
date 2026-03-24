#include <shared_mutex>
#include <mutex>
#include "LruCache.h"
#include "Logger.h"
#include "structs.h"
#include <optional>
#include <vector>
#include <format>

LruCache::LruCache(Logger& logg): logg_(logg) {}

[[nodiscard]] std::optional<std::vector<Route>> LruCache::Get(const HashKey& key) {
    std::shared_lock l(mtx_);

    auto it  = cache_.find(key);
    auto now = Clock::now();

    if (it == cache_.end()) {
      logg_.Info(std::format("[INFO][CACHE] miss {} -> {}  {} \n", key.from, key.to, key.date ));
      return std::nullopt;
    }

    auto& entry = it->second;
    if (IsExpired(now, it)) { //TTL
      auto list_it = entry.it; 
      cache_.erase(it);
      lru_list_.erase(list_it);
      logg_.Info(std::format("[Cache] destroy"));
      return std::nullopt;
    }

    logg_.Info(std::format("[INFO][CACHE] hit: {} -> {}  {} \n", key.from, key.to, key.date));

    lru_list_.splice(lru_list_.begin(), lru_list_, entry.it);

    return entry.routes;
  }

void LruCache::Put(const HashKey& key, std::vector<Route>& routes) {
    std::unique_lock l(mtx_);

    logg_.Info(std::format("[INFO][CACHE] put: {} -> {}  {} \n", key.from, key.to, key.date));

    if (!cache_.contains(key)) {
      if (cache_.size() >= MAX_SIZE) EvictOldest();
      lru_list_.push_front(key);
      cache_.insert( {key, {routes, lru_list_.begin(), Clock::now()}} );
    }
  }