#pragma once

#include "../Interfaces/PricingStrategy.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

class StaticPricing final : public IPricingStrategy {
public:
    bool calculateHourlyRate(
        const PricingContext& context,
        double& rate
    ) const override {
        rate = context.baseHourlyRate;
        return true;
    }
};

class SurgePricing final : public IPricingStrategy {
public:
    bool calculateHourlyRate(
        const PricingContext& context,
        double& rate
    ) const override {
        const double occupancyIncrease = context.occupancyRatio * 0.50;
        const double peakIncrease = context.peakHour ? 0.20 : 0.0;
        const double eventIncrease = context.eventMultiplier - 1.0;

        rate = context.baseHourlyRate *
            (1.0 + occupancyIncrease + peakIncrease + eventIncrease);
        return true;
    }
};

class AIPricing final : public IPricingStrategy {
public:
    bool calculateHourlyRate(
        const PricingContext&,
        double&
    ) const override {
        // The model is not connected yet; PricingEngine falls back to SurgePricing.
        return false;
    }
};

enum class PricingMode {
    Static,
    Surge,
    AI
};

class PricingEngine {
private:
    const IPricingStrategy& aiPricing;
    const IPricingStrategy& surgePricing;
    const IPricingStrategy& staticPricing;

    bool tryStrategy(
        const IPricingStrategy& strategy,
        const PricingContext& context,
        double& rate
    ) const {
        double candidate = 0.0;
        if (!strategy.calculateHourlyRate(context, candidate) ||
            !std::isfinite(candidate)) {
            return false;
        }

        rate = std::max(
            context.minimumHourlyRate,
            std::min(candidate, context.maximumHourlyRate)
        );
        return true;
    }

    static void validate(const PricingContext& context) {
        if (!std::isfinite(context.baseHourlyRate) ||
            !std::isfinite(context.occupancyRatio) ||
            !std::isfinite(context.eventMultiplier) ||
            !std::isfinite(context.minimumHourlyRate) ||
            !std::isfinite(context.maximumHourlyRate)) {
            throw std::invalid_argument("Pricing inputs must be finite.");
        }

        if (context.occupancyRatio < 0.0 ||
            context.occupancyRatio > 1.0 ||
            context.eventMultiplier < 1.0 ||
            context.minimumHourlyRate <= 0.0 ||
            context.minimumHourlyRate > context.maximumHourlyRate ||
            context.baseHourlyRate < context.minimumHourlyRate ||
            context.baseHourlyRate > context.maximumHourlyRate) {
            throw std::invalid_argument("Pricing inputs are out of range.");
        }
    }

public:
    PricingEngine(
        const IPricingStrategy& ai,
        const IPricingStrategy& surge,
        const IPricingStrategy& fixed
    )
        : aiPricing(ai), surgePricing(surge), staticPricing(fixed) {
    }

    double calculateHourlyRate(
        const PricingContext& context,
        PricingMode mode
    ) const {
        validate(context);

        double rate = 0.0;
        if (mode == PricingMode::AI) {
            if (tryStrategy(aiPricing, context, rate) ||
                tryStrategy(surgePricing, context, rate) ||
                tryStrategy(staticPricing, context, rate)) {
                return rate;
            }
        } else if (mode == PricingMode::Surge) {
            if (tryStrategy(surgePricing, context, rate) ||
                tryStrategy(staticPricing, context, rate)) {
                return rate;
            }
        } else if (mode == PricingMode::Static) {
            if (tryStrategy(staticPricing, context, rate)) {
                return rate;
            }
        } else {
            throw std::invalid_argument("Unknown pricing mode.");
        }

        throw std::runtime_error("No pricing strategy could provide a rate.");
    }
};