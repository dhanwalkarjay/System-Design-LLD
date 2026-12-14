#include "Essentials/HttpServer.h"

#include <exception>
#include <iostream>

int main() {
    try {
        ParkingLotSystem parkingLot(10, 2, 4, 4);
        parkingLot.addEntrance(2);
        parkingLot.addExit(2);

        HttpServer server(parkingLot, 8080);
        server.run();
    } catch (const std::exception& error) {
        std::cerr << "Parking application error: "
                  << error.what() << '\n';
        return 1;
    }

    return 0;
}
