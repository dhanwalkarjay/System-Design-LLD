#pragma once

#include "ParkingInventory.h"
#include "ParkingRate.cpp"
#include "ParkingTicket.cpp"

#include <stdexcept>

class Entrance {
private:
    int id;
    ParkingInventory& inventory;
    const ParkingRate& parkingRate;

public:
    Entrance(
        int entranceId,
        ParkingInventory& parkingInventory,
        const ParkingRate& rate
    )
        : id(entranceId),
          inventory(parkingInventory),
          parkingRate(rate) {
    }

    ParkingTicket getTicket(
        int ticketNumber,
        const IVehicle& vehicle,
        std::time_t entryTime,
        PricingContext context,
        PricingMode mode
    ) {
        if (ticketNumber <= 0) {
            throw std::invalid_argument("Ticket number must be positive.");
        }
        if (inventory.freeCount() == 0) {
            throw std::runtime_error("Parking lot is full.");
        }
        if (vehicle.getLicensePlate().empty()) {
            throw std::invalid_argument("Vehicle license plate is required.");
        }

        context.occupancyRatio = inventory.occupancyRatio();
        const double hourlyRate = parkingRate.calculateRate(context, mode);
        const int spotId = inventory.parkVehicle(vehicle);
        if (spotId == -1) {
            throw std::runtime_error(
                "No compatible parking spot is available for this vehicle."
            );
        }

        return ParkingTicket(
            ticketNumber,
            entryTime,
            hourlyRate,
            spotId,
            vehicle.getLicensePlate(),
            vehicle.getType()
        );
    }
};