#pragma once

#include "../Interfaces/ParkingSpot.cpp"

class Handicaped : public IParkingSpot {
public:
    explicit Handicaped(int id)
        : IParkingSpot(id, ParkingSpotType::Handicapped) {
    }
};