#pragma once

#include "Vehicle.cpp"

#include <stdexcept>

enum class ParkingSpotType {
    Handicapped,
    Compact,
    Large,
    Motorcycle
};

inline const char* parkingSpotTypeName(ParkingSpotType type) {
    switch (type) {
    case ParkingSpotType::Handicapped:
        return "Handicapped";
    case ParkingSpotType::Compact:
        return "Compact";
    case ParkingSpotType::Large:
        return "Large";
    case ParkingSpotType::Motorcycle:
        return "Motorcycle";
    }

    return "Unknown";
}

class IParkingSpot {
private:
    int id;
    bool occupied;
    ParkingSpotType type;

public:
    IParkingSpot(int spotId, ParkingSpotType spotType)
        : id(spotId), occupied(false), type(spotType) {
        if (spotId <= 0) {
            throw std::invalid_argument("Parking spot ID must be positive.");
        }
    }

    virtual ~IParkingSpot() = default;

    int getId() const {
        return id;
    }

    bool getIsFree() const {
        return !occupied;
    }

    ParkingSpotType getType() const {
        return type;
    }

    bool canFit(const IVehicle& vehicle) const {
        if (occupied) {
            return false;
        }

        if (type == ParkingSpotType::Handicapped) {
            return vehicle.hasHandicappedPermit();
        }

        switch (vehicle.getType()) {
        case VehicleType::Motorcycle:
            return type == ParkingSpotType::Motorcycle;
        case VehicleType::Car:
            return type == ParkingSpotType::Compact ||
                type == ParkingSpotType::Large;
        case VehicleType::Truck:
        case VehicleType::Van:
            return type == ParkingSpotType::Large;
        }

        return false;
    }

    bool occupy() {
        if (occupied) {
            return false;
        }
        occupied = true;
        return true;
    }

    bool release() {
        if (!occupied) {
            return false;
        }
        occupied = false;
        return true;
    }
};
