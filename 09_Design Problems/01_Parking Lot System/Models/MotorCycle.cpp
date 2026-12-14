#pragma once

#include "../Interfaces/ParkingSpot.cpp"

class MotorCycle : public IParkingSpot {
public:
    explicit MotorCycle(int id)
        : IParkingSpot(id, ParkingSpotType::Motorcycle) {
    }
};