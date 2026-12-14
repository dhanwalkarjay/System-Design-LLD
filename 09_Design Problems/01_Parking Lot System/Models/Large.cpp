#pragma once

#include "../Interfaces/ParkingSpot.cpp"

class Large : public IParkingSpot {
public:
    explicit Large(int id)
        : IParkingSpot(id, ParkingSpotType::Large) {
    }
};