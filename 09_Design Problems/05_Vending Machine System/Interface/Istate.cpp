#include <iostream>
#include "../VendingMachine.cpp"

using namespace std;

class IState {
    public:
        virtual void insertMoney(VendingMachine machine, int amount) = 0;
        virtual void pressBtn(VendingMachine machine, int slotNumber) = 0;
        virtual void returnChange(int amount) = 0;
        virtual void updateInventory(VendingMachine machine, int slotNumber) = 0;
        virtual void dispenseProduct(VendingMachine machine, int slotNumber) = 0;
};