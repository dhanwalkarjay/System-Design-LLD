#pragma once

#include "../Interfaces/Vehicle.cpp"

class Van : public IVehicle {
private:
    std::string licensePlate;
    bool handicappedPermit;

public:
    explicit Van(
        const std::string& plate,
        bool hasPermit = false
    )
        : licensePlate(plate), handicappedPermit(hasPermit) {
    }

    const std::string& getLicensePlate() const override {
        return licensePlate;
    }

    VehicleType getType() const override {
        return VehicleType::Van;
    }

    bool hasHandicappedPermit() const override {
        return handicappedPermit;
    }
};