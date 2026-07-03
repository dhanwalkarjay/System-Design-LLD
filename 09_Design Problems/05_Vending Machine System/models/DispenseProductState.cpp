#include <iostream>
#include "../Interface/IState.cpp"

using namespace std;

class DespenseProductState : public IState {

    VendingMachine machine;

    DespenseProductState(VendingMachine machine) {
        this->machine = machine;
    }

    public:
        void dispenseProduct(int slotNumber) {
            cout << "Dispensing product from slot: " << slotNumber << endl;
        }
};