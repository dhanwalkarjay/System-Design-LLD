#include <iostream>

using namespace std;

class Admin {
    string name;
    int id;
    string email;
    string password;

    public:
        void login() {
            cout << "Admin logged in successfully." << endl;
        }

        void logout() {
            cout << "Admin logout successfully." << endl;
        }
        
        void addProduct() {
            cout << "Product added successfully." << endl;
        }

        void removeProduct() {
            cout << "Product removed successfully." << endl;
        }

        void updateInventory() {
            cout << "Inventory updated successfully." << endl;
        }

        void collectCash() {
            cout << "Cash collected successfully." << endl;
        }
};