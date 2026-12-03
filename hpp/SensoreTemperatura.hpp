#pragma once

#include "Sensore.hpp"

#include <random>
#include <string_view>

class SensoreTemperatura final : public Sensore {
    std::mt19937 generatore_{std::random_device{}()};
    std::uniform_real_distribution<double> distribuzione_{18.0, 30.0};

public:
    double leggi() override {
        return distribuzione_(generatore_);
    }

    std::string_view topic() const noexcept override {
        return mqtt_topics::temperatura;
    }
};
