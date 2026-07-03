#include <iostream>
#include <list>
#include "Slot.cpp"
#include "../models/Product.cpp"

using namespace std;

class Rack {
    int RackNumber;
    list<Slot> slots;

    public:
        bool addProduct(Product product, int slotNumber) {
            return true;    
        }

        bool removeProduct(Product product, int slotNumber) {
            return true;
        }

};