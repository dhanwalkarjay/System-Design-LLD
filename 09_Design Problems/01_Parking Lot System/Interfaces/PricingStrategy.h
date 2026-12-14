#pragma once

struct PricingContext {
    double baseHourlyRate;
    double occupancyRatio;
    bool peakHour;
    double eventMultiplier;
    double minimumHourlyRate;
    double maximumHourlyRate;
};

class IPricingStrategy {
public:
    virtual ~IPricingStrategy() = default;

    virtual bool calculateHourlyRate(
        const PricingContext& context,
        double& rate
    ) const = 0;
};