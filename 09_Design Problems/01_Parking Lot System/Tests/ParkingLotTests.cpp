#include "../Main Class (Singleton DP Impli. Here)/ParkingLotSystem.cpp"
#include "../VehicleTypes/Bike.cpp"
#include "../VehicleTypes/Car.cpp"
#include "../VehicleTypes/Truck.cpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {

bool nearlyEqual(double left, double right) {
    return std::fabs(left - right) < 0.000001;
}

class UnavailablePricing final : public IPricingStrategy {
public:
    bool calculateHourlyRate(
        const PricingContext&,
        double&
    ) const override {
        return false;
    }
};

void testVehicleCompatibleSpotsAndCapacity() {
    ParkingInventory inventory(1, 1, 1, 1);
    Car permitCar("HANDICAP-1", true);
    Car regularCar("CAR-1");
    Truck truck("TRUCK-1");
    Bike motorcycle("BIKE-1");
    Car extraCar("CAR-2");

    assert(inventory.parkVehicle(permitCar) == 1);
    assert(inventory.parkVehicle(regularCar) == 2);
    assert(inventory.parkVehicle(truck) == 3);
    assert(inventory.parkVehicle(motorcycle) == 4);
    assert(inventory.parkVehicle(extraCar) == -1);
    assert(inventory.occupied() == 4);
    assert(nearlyEqual(inventory.occupancyRatio(), 1.0));

    assert(inventory.releaseSpot(2));
    assert(!inventory.releaseSpot(2));
    assert(inventory.parkVehicle(extraCar) == 2);
}

void testPricingStrategiesAndFallback() {
    const PricingContext context{
        50.0,
        0.75,
        false,
        1.0,
        35.0,
        120.0
    };

    ParkingRate parkingRate;
    assert(nearlyEqual(
        parkingRate.calculateRate(context, PricingMode::Static),
        50.0
    ));
    assert(nearlyEqual(
        parkingRate.calculateRate(context, PricingMode::Surge),
        68.75
    ));
    assert(nearlyEqual(
        parkingRate.calculateRate(context, PricingMode::AI),
        68.75
    ));

    UnavailablePricing unavailable;
    SurgePricing surge;
    StaticPricing fixed;
    PricingEngine fallbackEngine(unavailable, surge, fixed);
    assert(nearlyEqual(
        fallbackEngine.calculateHourlyRate(context, PricingMode::AI),
        68.75
    ));

    PricingEngine staticFallback(unavailable, unavailable, fixed);
    assert(nearlyEqual(
        staticFallback.calculateHourlyRate(context, PricingMode::AI),
        50.0
    ));
}

void testCashCheckoutAndRetry() {
    ParkingLotSystem parkingLot(1, 1, 1, 1);
    Car car("CASH-1");
    const std::time_t entryTime = 1700000000;

    ParkingTicket& ticket = parkingLot.issueTicket(
        1,
        car,
        entryTime,
        1.0,
        PricingMode::Static
    );
    assert(parkingLot.occupied() == 1);

    double amountDue = 0.0;
    double changeDue = 0.0;
    bool paid = parkingLot.processCashExit(
        1,
        ticket.getTicketNumber(),
        entryTime + (90 * 60),
        50.0,
        amountDue,
        changeDue
    );
    assert(!paid);
    assert(nearlyEqual(amountDue, 100.0));
    assert(parkingLot.occupied() == 1);
    assert(!ticket.isPaid());

    paid = parkingLot.processCashExit(
        1,
        ticket.getTicketNumber(),
        entryTime + (90 * 60),
        125.0,
        amountDue,
        changeDue
    );
    assert(paid);
    assert(nearlyEqual(amountDue, 100.0));
    assert(nearlyEqual(changeDue, 25.0));
    assert(parkingLot.occupied() == 0);
    assert(ticket.isPaid());

    paid = parkingLot.processCashExit(
        1,
        ticket.getTicketNumber(),
        entryTime + (3 * 60 * 60),
        0.0,
        amountDue,
        changeDue
    );
    assert(paid);
    assert(nearlyEqual(amountDue, 100.0));
    assert(nearlyEqual(changeDue, 25.0));
    assert(parkingLot.occupied() == 0);
}

void testSameSecondExitUsesMinimumOneHour() {
    ParkingLotSystem parkingLot(1, 1, 1, 1);
    Car car("QUICK-EXIT");
    const std::time_t timestamp = 1700000000;
    ParkingTicket& ticket = parkingLot.issueTicket(
        1,
        car,
        timestamp,
        1.0,
        PricingMode::Static
    );

    double amountDue = 0.0;
    double changeDue = 0.0;
    const bool paid = parkingLot.processCashExit(
        1,
        ticket.getTicketNumber(),
        timestamp,
        50.0,
        amountDue,
        changeDue
    );
    assert(paid);
    assert(nearlyEqual(amountDue, 50.0));
    assert(nearlyEqual(changeDue, 0.0));
    assert(parkingLot.occupied() == 0);
}

void testInvalidPricingContextIsRejected() {
    ParkingRate parkingRate;
    const PricingContext invalidContext{
        50.0,
        1.1,
        false,
        1.0,
        35.0,
        120.0
    };

    bool threw = false;
    try {
        parkingRate.calculateRate(invalidContext, PricingMode::AI);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
}

}

int main() {
    testVehicleCompatibleSpotsAndCapacity();
    testPricingStrategiesAndFallback();
    testCashCheckoutAndRetry();
    testSameSecondExitUsesMinimumOneHour();
    testInvalidPricingContextIsRejected();
    std::cout << "All parking lot tests passed.\n";
    return 0;
}
