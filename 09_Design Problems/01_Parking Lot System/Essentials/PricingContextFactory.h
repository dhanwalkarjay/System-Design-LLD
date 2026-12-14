#pragma once

#include "../Interfaces/PricingStrategy.h"

#include <ctime>
#include <stdexcept>

class PricingContextFactory {
public:
    static PricingContext create(
        double baseHourlyRate,
        double occupancyRatio,
        double eventMultiplier,
        double minimumHourlyRate,
        double maximumHourlyRate,
        std::time_t timestamp
    ) {
        const std::tm* localTime = std::localtime(&timestamp);
        if (localTime == nullptr) {
            throw std::runtime_error(
                "Could not determine local time for pricing."
            );
        }

        const bool weekday =
            localTime->tm_wday >= 1 && localTime->tm_wday <= 5;
        const bool morningPeak =
            localTime->tm_hour >= 7 && localTime->tm_hour < 10;
        const bool eveningPeak =
            localTime->tm_hour >= 16 && localTime->tm_hour < 19;

        return PricingContext{
            baseHourlyRate,
            occupancyRatio,
            weekday && (morningPeak || eveningPeak),
            eventMultiplier,
            minimumHourlyRate,
            maximumHourlyRate
        };
    }
};
