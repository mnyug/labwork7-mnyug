#pragma once

#include <string>
#include <vector>

struct Leg {
  std::string from;
  std::string to;
  std::string transport_type;
  std::string departure;
  std::string arrival;
};

struct Route {
  std::vector<Leg> legs;
  bool             has_transfers;
  std::string      transfer_city;
  std::string      departure;
  std::string      arrival;
};

struct HashKey {
  std::string from;
  std::string to;
  std::string date;

  bool operator==(const HashKey& other) const {
    return other.date == date && other.to == to && other.from == from;
  }

};

namespace std {
  template<>
  struct hash<HashKey> {
    size_t operator()(const HashKey& other ) const {
      size_t h1 = std::hash<std::string>{}(other.from);
      size_t h2 = std::hash<std::string>{}(other.to);
      size_t h3 = std::hash<std::string>{}(other.date);
        return h1 ^ (h2 << 1) ^ (h3 << 2);
    }
  };
}  // namespace std