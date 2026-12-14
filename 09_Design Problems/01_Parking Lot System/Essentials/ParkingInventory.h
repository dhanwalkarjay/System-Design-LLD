#pragma once

#include "../Models/Compact.cpp"
#include "../Models/Handicaped.cpp"
#include "../Models/Large.cpp"
#include "../Models/MotorCycle.cpp"

#include <cstddef>
#include <map>
#include <memory>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

struct ParkingSpotStatus {
    int id;
    ParkingSpotType type;
    bool occupied;
};

class ParkingInventory {
private:
    static const std::size_t MaximumCapacity = 40000;

    std::map<int, std::unique_ptr<IParkingSpot>> spots;
    std::map<ParkingSpotType, std::set<int>> freeSpotIdsByType;
    std::map<ParkingSpotType, std::size_t> capacityByType;
    int nextSpotId;
    std::size_t occupiedCount;

    template <typename SpotType>
    void addSpots(std::size_t count) {
        for (std::size_t index = 0; index < count; ++index) {
            std::unique_ptr<IParkingSpot> spot(
                new SpotType(nextSpotId++)
            );
            const int spotId = spot->getId();
            const ParkingSpotType type = spot->getType();
            spots.emplace(spotId, std::move(spot));
            freeSpotIdsByType[type].insert(spotId);
            ++capacityByType[type];
        }
    }

    int occupySpotType(
        const IVehicle& vehicle,
        ParkingSpotType type
    ) {
        auto freeIds = freeSpotIdsByType.find(type);
        if (freeIds == freeSpotIdsByType.end() || freeIds->second.empty()) {
            return -1;
        }

        const int spotId = *freeIds->second.begin();
        IParkingSpot& spot = *spots.at(spotId);
        if (!spot.canFit(vehicle) || !spot.occupy()) {
            throw std::logic_error("Parking spot availability is inconsistent.");
        }

        freeIds->second.erase(freeIds->second.begin());
        ++occupiedCount;
        return spotId;
    }

public:
    ParkingInventory(
        std::size_t compactCount,
        std::size_t handicappedCount,
        std::size_t largeCount,
        std::size_t motorcycleCount
    )
        : nextSpotId(1), occupiedCount(0) {
        if (compactCount > MaximumCapacity ||
            handicappedCount > MaximumCapacity - compactCount ||
            largeCount > MaximumCapacity - compactCount - handicappedCount ||
            motorcycleCount >
                MaximumCapacity - compactCount - handicappedCount - largeCount) {
            throw std::invalid_argument(
                "Parking inventory cannot exceed 40000 spots."
            );
        }

        addSpots<Handicaped>(handicappedCount);
        addSpots<Compact>(compactCount);
        addSpots<Large>(largeCount);
        addSpots<MotorCycle>(motorcycleCount);

        if (spots.empty()) {
            throw std::invalid_argument(
                "Parking inventory must contain at least one spot."
            );
        }
    }

    int parkVehicle(const IVehicle& vehicle) {
        if (vehicle.hasHandicappedPermit()) {
            const int handicappedSpot = occupySpotType(
                vehicle,
                ParkingSpotType::Handicapped
            );
            if (handicappedSpot != -1) {
                return handicappedSpot;
            }
        }

        switch (vehicle.getType()) {
        case VehicleType::Motorcycle:
            return occupySpotType(vehicle, ParkingSpotType::Motorcycle);
        case VehicleType::Car: {
            const int compactSpot =
                occupySpotType(vehicle, ParkingSpotType::Compact);
            return compactSpot != -1
                ? compactSpot
                : occupySpotType(vehicle, ParkingSpotType::Large);
        }
        case VehicleType::Truck:
        case VehicleType::Van:
            return occupySpotType(vehicle, ParkingSpotType::Large);
        }

        return -1;
    }

    bool releaseSpot(int spotId) {
        const auto spot = spots.find(spotId);
        if (spot == spots.end() || !spot->second->release()) {
            return false;
        }

        freeSpotIdsByType[spot->second->getType()].insert(spotId);
        --occupiedCount;
        return true;
    }

    std::size_t capacity() const {
        return spots.size();
    }

    std::size_t occupied() const {
        return occupiedCount;
    }

    std::size_t freeCount() const {
        return spots.size() - occupiedCount;
    }

    std::size_t capacity(ParkingSpotType type) const {
        const auto count = capacityByType.find(type);
        return count == capacityByType.end() ? 0 : count->second;
    }

    std::size_t freeCount(ParkingSpotType type) const {
        const auto spotsOfType = freeSpotIdsByType.find(type);
        return spotsOfType == freeSpotIdsByType.end()
            ? 0
            : spotsOfType->second.size();
    }

    double occupancyRatio() const {
        return static_cast<double>(occupiedCount) /
            static_cast<double>(spots.size());
    }

    std::vector<ParkingSpotStatus> getSpotStatuses() const {
        std::vector<ParkingSpotStatus> statuses;
        statuses.reserve(spots.size());
        for (const auto& entry : spots) {
            statuses.push_back(ParkingSpotStatus{
                entry.first,
                entry.second->getType(),
                !entry.second->getIsFree()
            });
        }
        return statuses;
    }
};
