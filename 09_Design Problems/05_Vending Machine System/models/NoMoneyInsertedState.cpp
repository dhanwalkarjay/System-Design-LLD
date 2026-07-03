#include <iostream>
#include "../VendingMachine.cpp"
#include "../Interface/Istate.cpp"

using namespace std;

class NoMoneyInsertedState : public IState {

    VendingMachine machine;

    NoMoneyInsertedState(VendingMachine machine) {
        this->machine = machine;
    }
    
    public:
        void insertMoney(VendingMachine machine, int amount) {
            cout << "Money inserted: " << amount << endl;
            // Transition to MoneyInsertedState
        }

        void pressBtn(VendingMachine machine, int slotNumber) {
            cout << "Please insert money first." << endl;
        }

        void returnChange(int amount) {
            cout << "No money to return." << endl;
        }

        void updateInventory(VendingMachine machine, int slotNumber) {
            cout << "Cannot update inventory without money." << endl;
        }

        void dispenseProduct(VendingMachine machine, int slotNumber) {
            cout << "Cannot dispense product without money." << endl;
        }
};