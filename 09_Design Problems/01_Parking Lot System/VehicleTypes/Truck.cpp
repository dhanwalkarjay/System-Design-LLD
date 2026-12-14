#pragma once

#include "../Interfaces/Vehicle.cpp"

class Truck : public IVehicle {
private:
    std::string licensePlate;
    bool handicappedPermit;

public:
    explicit Truck(
        const std::string& plate,
        bool hasPermit = false
    )
        : licensePlate(plate), handicappedPermit(hasPermit) {
    }

    const std::string& getLicensePlate() const override {
        return licensePlate;
    }

    VehicleType getType() const override {
        return VehicleType::Truck;
    }

    bool hasHandicappedPermit() const override {
        return handicappedPermit;
    }
};