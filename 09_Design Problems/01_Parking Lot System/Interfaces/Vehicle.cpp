#pragma once

#include <string>

enum class VehicleType {
    Motorcycle,
    Car,
    Truck,
    Van
};

class IVehicle {
public:
    virtual ~IVehicle() = default;

    virtual const std::string& getLicensePlate() const = 0;
    virtual VehicleType getType() const = 0;
    virtual bool hasHandicappedPermit() const = 0;
};

inline const char* vehicleTypeName(VehicleType type) {
    switch (type) {
    case VehicleType::Motorcycle:
        return "Motorcycle";
    case VehicleType::Car:
        return "Car";
    case VehicleType::Truck:
        return "Truck";
    case VehicleType::Van:
        return "Van";
    }

    return "Unknown";
}
