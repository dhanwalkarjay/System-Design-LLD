#pragma once

#include "ParkingInventory.h"

#include <ostream>

class DisplayBoard {
public:
    void showFree(
        const ParkingInventory& inventory,
        std::ostream& output
    ) const {
        output << "Compact: "
               << inventory.freeCount(ParkingSpotType::Compact) << '/'
               << inventory.capacity(ParkingSpotType::Compact)
               << " available\n";
        output << "Handicapped: "
               << inventory.freeCount(ParkingSpotType::Handicapped) << '/'
               << inventory.capacity(ParkingSpotType::Handicapped)
               << " available\n";
        output << "Large: "
               << inventory.freeCount(ParkingSpotType::Large) << '/'
               << inventory.capacity(ParkingSpotType::Large)
               << " available\n";
        output << "Motorcycle: "
               << inventory.freeCount(ParkingSpotType::Motorcycle) << '/'
               << inventory.capacity(ParkingSpotType::Motorcycle)
               << " available\n";
    }

    void sendParkingFullNotification(std::ostream& output) const {
        output << "Parking lot is full.\n";
    }
};
