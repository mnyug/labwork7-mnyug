#include "Api.h"
#include <string>
#include <cstdlib>
#include <expected>


Api::Api(std::string date, std::string from, std::string to ): 
      date_(date), 
      from_(from), 
      to_(to) { api_key_ = std::getenv("API_KEY"); }

std::expected<cpr::Response, std::string> Api::Get() {
    cpr::Response response = cpr::Get(
      cpr::Url{"https://api.rasp.yandex-net.ru/v3.0/search/"},
      cpr::Parameters{
          {"apikey",    api_key_},
          {"from",      from_},
          {"to",        to_},
          {"transfers", "true"},
          {"lang",      "ru_RU"},
          {"date",      date_}
      }
    );

    if (response.status_code != 200) {
      switch (response.status_code) {
        case 400: return std::unexpected("Неверный формат даты");
        case 401: return std::unexpected("Неверный API ключ");
        case 429: return std::unexpected("Слишком много запросов");
        default:  return std::unexpected("Ошибка сервера");
      }
    }

    return response;
  }