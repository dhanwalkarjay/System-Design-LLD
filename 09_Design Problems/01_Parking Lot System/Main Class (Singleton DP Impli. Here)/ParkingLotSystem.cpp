#pragma once

#include "../Essentials/Entrance.cpp"
#include "../Essentials/Exit.cpp"
#include "../Essentials/DisplayBoard.cpp"
#include "../Essentials/PricingContextFactory.h"

#include <cmath>
#include <ctime>
#include <limits>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

struct ActiveTicketStatus {
    int ticketNumber;
    int spotId;
    std::string licensePlate;
    VehicleType vehicleType;
    std::time_t entryTime;
    double hourlyRate;
};

class ParkingLotSystem {
private:
    ParkingInventory inventory;
    ParkingRate parkingRate;
    DisplayBoard displayBoard;
    std::map<int, std::unique_ptr<Entrance>> entrances;
    std::map<int, std::unique_ptr<Exit>> exits;
    std::map<int, ParkingTicket> tickets;
    std::map<std::string, int> activeLicensePlates;
    int nextTicketNumber;
    double baseHourlyRate;
    double minimumHourlyRate;
    double maximumHourlyRate;

    ParkingLotSystem()
        : ParkingLotSystem(24000, 2000, 9000, 5000) {
    }

public:
    ParkingLotSystem(
        std::size_t compactCount,
        std::size_t handicappedCount,
        std::size_t largeCount,
        std::size_t motorcycleCount,
        double baseRate = 50.0,
        double minimumRate = 35.0,
        double maximumRate = 120.0
    )
        : inventory(
              compactCount,
              handicappedCount,
              largeCount,
              motorcycleCount
          ),
          parkingRate(),
          nextTicketNumber(1),
          baseHourlyRate(baseRate),
          minimumHourlyRate(minimumRate),
          maximumHourlyRate(maximumRate) {
        if (!std::isfinite(baseHourlyRate) ||
            !std::isfinite(minimumHourlyRate) ||
            !std::isfinite(maximumHourlyRate) ||
            minimumHourlyRate <= 0.0 ||
            minimumHourlyRate > baseHourlyRate ||
            baseHourlyRate > maximumHourlyRate) {
            throw std::invalid_argument("Parking rate configuration is invalid.");
        }

        addEntrance(1);
        addExit(1);
    }

    static ParkingLotSystem& getInstance() {
        static ParkingLotSystem instance;
        return instance;
    }

    bool addEntrance(int entranceId) {
        if (entranceId <= 0 || entrances.find(entranceId) != entrances.end()) {
            return false;
        }

        entrances.emplace(
            entranceId,
            std::unique_ptr<Entrance>(
                new Entrance(entranceId, inventory, parkingRate)
            )
        );
        return true;
    }

    bool addExit(int exitId) {
        if (exitId <= 0 || exits.find(exitId) != exits.end()) {
            return false;
        }

        exits.emplace(
            exitId,
            std::unique_ptr<Exit>(new Exit(exitId, inventory))
        );
        return true;
    }

    ParkingTicket& issueTicket(
        int entranceId,
        const IVehicle& vehicle,
        std::time_t entryTime,
        double eventMultiplier = 1.0,
        PricingMode mode = PricingMode::AI
    ) {
        const auto entrance = entrances.find(entranceId);
        if (entrance == entrances.end()) {
            throw std::out_of_range("Entrance does not exist.");
        }
        if (vehicle.getLicensePlate().empty()) {
            throw std::invalid_argument("Vehicle license plate is required.");
        }
        if (activeLicensePlates.find(vehicle.getLicensePlate()) !=
            activeLicensePlates.end()) {
            throw std::logic_error("This vehicle already has an active ticket.");
        }
        if (nextTicketNumber == std::numeric_limits<int>::max()) {
            throw std::overflow_error("Ticket number limit reached.");
        }

        const PricingContext context = PricingContextFactory::create(
            baseHourlyRate,
            inventory.occupancyRatio(),
            eventMultiplier,
            minimumHourlyRate,
            maximumHourlyRate,
            entryTime
        );

        ParkingTicket ticket = entrance->second->getTicket(
            nextTicketNumber,
            vehicle,
            entryTime,
            context,
            mode
        );

        const int ticketNumber = nextTicketNumber;
        const auto inserted = tickets.emplace(ticketNumber, ticket);
        if (!inserted.second) {
            inventory.releaseSpot(ticket.getParkingSpotId());
            throw std::logic_error("Ticket number already exists.");
        }

        activeLicensePlates.emplace(
            vehicle.getLicensePlate(),
            ticketNumber
        );
        ++nextTicketNumber;
        return inserted.first->second;
    }

    bool processCashExit(
        int exitId,
        int ticketNumber,
        std::time_t exitTime,
        double cashTendered,
        double& amountDue,
        double& changeDue
    ) {
        const auto exit = exits.find(exitId);
        if (exit == exits.end()) {
            throw std::out_of_range("Exit does not exist.");
        }

        const auto ticket = tickets.find(ticketNumber);
        if (ticket == tickets.end()) {
            throw std::out_of_range("Parking ticket does not exist.");
        }

        CashPayment payment;
        const bool paid = exit->second->processCashPayment(
            ticket->second,
            exitTime,
            cashTendered,
            payment,
            amountDue,
            changeDue
        );

        if (paid) {
            activeLicensePlates.erase(
                ticket->second.getVehicleLicensePlate()
            );
        }
        return paid;
    }

    bool isFull() const {
        return inventory.freeCount() == 0;
    }

    std::size_t capacity() const {
        return inventory.capacity();
    }

    std::size_t occupied() const {
        return inventory.occupied();
    }

    double occupancyRatio() const {
        return inventory.occupancyRatio();
    }

    void showAvailability(std::ostream& output) const {
        displayBoard.showFree(inventory, output);
        if (isFull()) {
            displayBoard.sendParkingFullNotification(output);
        }
    }

    std::vector<ParkingSpotStatus> getSpotStatuses() const {
        return inventory.getSpotStatuses();
    }

    std::vector<ActiveTicketStatus> getActiveTicketStatuses() const {
        std::vector<ActiveTicketStatus> activeTickets;
        for (const auto& entry : tickets) {
            const ParkingTicket& ticket = entry.second;
            if (!ticket.isPaid()) {
                activeTickets.push_back(ActiveTicketStatus{
                    ticket.getTicketNumber(),
                    ticket.getParkingSpotId(),
                    ticket.getVehicleLicensePlate(),
                    ticket.getVehicleType(),
                    ticket.getEntryTime(),
                    ticket.getHourlyRateAtEntry()
                });
            }
        }
        return activeTickets;
    }
};
