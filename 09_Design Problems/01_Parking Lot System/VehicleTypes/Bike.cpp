#pragma once

#include "../Interfaces/Vehicle.cpp"

class Bike : public IVehicle {
private:
    std::string licensePlate;
    bool handicappedPermit;

public:
    explicit Bike(
        const std::string& plate,
        bool hasPermit = false
    )
        : licensePlate(plate), handicappedPermit(hasPermit) {
    }

    const std::string& getLicensePlate() const override {
        return licensePlate;
    }

    VehicleType getType() const override {
        return VehicleType::Motorcycle;
    }

    bool hasHandicappedPermit() const override {
        return handicappedPermit;
    }
};