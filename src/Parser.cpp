
#include "Parser.h"
#include "structs.h"
#include <cpr/cpr.h>
#include <stdexcept>
#include <vector>



Parser::Parser(const cpr::Response& response) {
  try {
    data_ = json::parse(response.text);
  } catch (...) {
    throw std::runtime_error("Invalid JSON response");
  }

}

[[nodiscard]] std::vector<Route> Parser::ParseFor() {
  std::vector<Route> routes;
  for (auto& segment: data_["segments"]) {
    Route route;
    if (!segment["has_transfers"]) {
      Leg leg;
      leg.from           = segment ["from"]["title"];
      leg.to             = segment ["to"]["title"];
      leg.transport_type = segment ["thread"]["transport_type"];
      leg.arrival        = segment ["arrival"];
      leg.departure      = segment ["departure"];
      route.legs.push_back(leg);

      route.has_transfers = segment["has_transfers"];
      route.departure     = segment["departure"];
      route.arrival       = segment["arrival"];
      
      routes.push_back(route);

    } else {
      route.transfer_city = segment["transfers"][0]["title"];
      for (auto& detail : segment["details"]) {
        if (detail.contains("is_transfer")) continue;
        Leg leg;
        leg.from           = detail["from"]["title"];
        leg.to             = detail["to"]["title"];
        leg.transport_type = detail["thread"]["transport_type"];
        leg.arrival        = detail["arrival"];
        leg.departure      = detail["departure"];
        route.legs.push_back(leg);
      }

      if (route.legs.size() <= 2) {
        route.has_transfers = segment["has_transfers"];
        route.departure     = segment["departure"];
        route.arrival       = segment["arrival"];
        routes.push_back(route);
      }
    }
  }
  return routes;
}
