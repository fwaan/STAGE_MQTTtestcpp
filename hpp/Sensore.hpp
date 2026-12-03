#pragma once

#include <string_view>

namespace mqtt_topics {
inline constexpr std::string_view temperatura = "casa/temperatura";
inline constexpr std::string_view umidita = "casa/umidita";
}

class Sensore {
public:
    virtual ~Sensore() = default;

    virtual double leggi() = 0;
    virtual std::string_view topic() const noexcept = 0;
};
