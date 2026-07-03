#include <iostream>
#include "../VendingMachine.cpp"
#include "../Interface/Istate.cpp"

using namespace std;

class MoneyInsertedState : public IState {

    VendingMachine machine;

    MoneyInsertedState(VendingMachine machine) {
        this->machine = machine;
    }
    
    public:
        void insertMoney(VendingMachine machine, int amount) {
            cout << "Money already inserted: " << amount << endl;
        }

        void pressBtn(VendingMachine machine, int slotNumber) {
            cout << "Dispensing product from slot: " << slotNumber << endl;
            // Transition to NoMoneyInsertedState
        }

        void returnChange(int amount) {
            cout << "Returning change: " << amount << endl;
            // Transition to NoMoneyInsertedState
        }

        void updateInventory(VendingMachine machine, int slotNumber) {
            cout << "Cannot update inventory while money is inserted." << endl;
        }

        void dispenseProduct(VendingMachine machine, int slotNumber) {
            cout << "Dispensing product from slot: " << slotNumber << endl;
            // Transition to NoMoneyInsertedState
        }
};