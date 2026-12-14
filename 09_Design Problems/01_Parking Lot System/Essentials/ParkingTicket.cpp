#pragma once

#include "../Interfaces/Vehicle.cpp"

#include <algorithm>
#include <cmath>
#include <ctime>
#include <stdexcept>
#include <string>

class ParkingTicket {
private:
    int ticketNo;
    std::time_t entryTimeStamp;
    std::time_t exitTimeStamp;
    int parkingSpotId;
    std::string vehicleLicensePlate;
    VehicleType vehicleType;
    double hourlyRateAtEntry;
    double price;
    double changeDue;
    bool paid;

public:
    ParkingTicket(
        int ticketNumber,
        std::time_t entryTime,
        double hourlyRate,
        int spotId,
        const std::string& licensePlate,
        VehicleType type
    )
        : ticketNo(ticketNumber),
          entryTimeStamp(entryTime),
          exitTimeStamp(0),
          parkingSpotId(spotId),
          vehicleLicensePlate(licensePlate),
          vehicleType(type),
          hourlyRateAtEntry(hourlyRate),
          price(0.0),
          changeDue(0.0),
          paid(false) {
        if (ticketNo <= 0 || parkingSpotId <= 0 ||
            vehicleLicensePlate.empty()) {
            throw std::invalid_argument(
                "Ticket/spot IDs and vehicle plate must be valid."
            );
        }
        if (!std::isfinite(hourlyRateAtEntry) || hourlyRateAtEntry <= 0.0) {
            throw std::invalid_argument(
                "Hourly rate must be a positive finite value."
            );
        }
    }

    double calculatePrice(std::time_t exitTime) {
        if (paid) {
            return price;
        }
        if (exitTime < entryTimeStamp) {
            throw std::invalid_argument("Exit time cannot be earlier than entry time.");
        }

        const double durationSeconds =
            std::difftime(exitTime, entryTimeStamp);
        const double billedHours = std::max(
            1.0,
            std::ceil(durationSeconds / 3600.0)
        );

        exitTimeStamp = exitTime;
        price = billedHours * hourlyRateAtEntry;
        return price;
    }

    int getTicketNumber() const {
        return ticketNo;
    }

    int getParkingSpotId() const {
        return parkingSpotId;
    }

    std::time_t getEntryTime() const {
        return entryTimeStamp;
    }

    const std::string& getVehicleLicensePlate() const {
        return vehicleLicensePlate;
    }

    VehicleType getVehicleType() const {
        return vehicleType;
    }

    double getHourlyRateAtEntry() const {
        return hourlyRateAtEntry;
    }

    double getPrice() const {
        return price;
    }

    double getChangeDue() const {
        return changeDue;
    }

    bool isPaid() const {
        return paid;
    }

    void markPaid(double cashChangeDue) {
        if (!std::isfinite(cashChangeDue) || cashChangeDue < 0.0) {
            throw std::invalid_argument("Cash change must be non-negative.");
        }
        paid = true;
        changeDue = cashChangeDue;
    }
};
