#include <iostream>
#include "PricingStrategies.h"

class ParkingRate {
private:
    StaticPricing staticPricing;
    SurgePricing surgePricing;
    AIPricing aiPricing;
    PricingEngine engine;

public:
    ParkingRate()
        : engine(aiPricing, surgePricing, staticPricing) {
    }

    double calculateRate(
        const PricingContext& context,
        PricingMode mode
    ) const {
        return engine.calculateHourlyRate(context, mode);
    }
};