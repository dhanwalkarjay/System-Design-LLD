cmake_minimum_required(VERSION 3.10)
project(ParkingLotSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(parking_lot main.cpp)
add_executable(parking_lot_tests Tests/ParkingLotTests.cpp)

if(WIN32)
    target_link_libraries(parking_lot PRIVATE ws2_32)
endif()

file(COPY ui DESTINATION ${CMAKE_BINARY_DIR})

enable_testing()
add_test(NAME parking_lot_tests COMMAND parking_lot_tests)
