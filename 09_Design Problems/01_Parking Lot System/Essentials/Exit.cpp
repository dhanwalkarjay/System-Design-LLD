#pragma once

#include "CashPayment.cpp"
#include "ParkingInventory.h"
#include "ParkingTicket.cpp"
#include <stdexcept>

class Exit {
private:
    int id;

    ParkingInventory& inventory;

public:
    Exit(int exitId, ParkingInventory& parkingInventory)
        : id(exitId), inventory(parkingInventory) {
    }

    bool processCashPayment(
        ParkingTicket& ticket,
        std::time_t exitTime,
        double cashTendered,
        CashPayment& payment,
        double& amountDue,
        double& changeDue
    ) {
        if (ticket.isPaid()) {
            amountDue = ticket.getPrice();
            changeDue = ticket.getChangeDue();
            return true;
        }

        amountDue = ticket.calculatePrice(exitTime);
        double calculatedChange = 0.0;
        if (!payment.initiatePayment(
                amountDue,
                cashTendered,
                calculatedChange)) {
            changeDue = 0.0;
            return false;
        }

        if (!inventory.releaseSpot(ticket.getParkingSpotId())) {
            throw std::runtime_error(
                "Could not release the parking spot for this ticket."
            );
        }

        ticket.markPaid(calculatedChange);
        changeDue = calculatedChange;
        return true;
    }
};