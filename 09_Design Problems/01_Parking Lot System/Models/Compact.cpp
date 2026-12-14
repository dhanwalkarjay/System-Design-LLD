#pragma once

#include "../Interfaces/ParkingSpot.cpp"

class Compact : public IParkingSpot {
public:
    explicit Compact(int id)
        : IParkingSpot(id, ParkingSpotType::Compact) {
    }
};