#include <iostream>
#include "models/NoMoneyInsertedState.cpp"
#include "models/MoneyInsertedState.cpp"
#include "models/DespenseProductState.cpp"
#include "Interface/Istate.cpp"

using namespace std;

class VendingMachine {

    NoMoneyInsertedState noMoneyInsertedState(this);
    MoneyInsertedState moneyInsertedState(this);
    DespenseProductState despenseProductState(this);

    // State Pattern is used here
    IState *currentState;

    // Composition is used here
    list<Slots> slots;
    list<Slots> availableSlots;
    int collectedCash;
    list<Admin> admins;
    list<Product> productList;

    // Singleton Pattern is used here
    VendingMachine machineInstance = nullptr;

    VendingMachine() {}

    static VendingMachine getInstace() {
        if (machineInstance == nullptr) {
            machineInstance = new VendingMachine();
        }
        return machineInstance;
    }

    public:
        void setState(IState newState) {
            currentState = newState;
        }

        NoMoneyInsertedState getNoMoneyInsertedState() {
            return noMoneyInsertedState;
        }
        
        MoneyInsertedState getMoneyInsertedState() {
            return MoneyInsertedState;
        }

        DespenseProductState getDespenseProductState() {
            return DespenseProductState;
        }


        void slectProduct(int slotNumber) {
            currentState->pressBtn(this, slotNumber);
        }

        void insertMoney(int amount) {
            currentState->insertMoney(this, amount);
        }

        void pressBtn(int slotNumber) {
            currentState->pressBtn(this, slotNumber);
        }

        void updateInventory(int slotNumber) {
            currentState->updateInventory(this, slotNumber);
        }

        void dispenseProduct(int slotNumber) {
            currentState->dispenseProduct(this, slotNumber);
        }

        void returnChange(int amount) {
            currentState->returnChange(amount);
        }

        void showErrorMsg(string msg) {
            cout << "Error: " << msg << endl;
        }

        void addAdmin(Admin admin) {
            admins.push_back(admin);
        }

        void removeAdmin(Admin admin) {
            admins.remove(admin);
        }

        void ValidateAdmin(Admin admin) {
            // Validate admin credentials
        }

        void openCashDespenser() {
            // Open cash despense
        }

        void searchProduct(string productName) {
            // Search product in the inventory
        }
};