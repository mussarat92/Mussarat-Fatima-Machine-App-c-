#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <limits>
using namespace std;

// Class representing an item in the vending machine
class Item {
public:
    string code;       // Unique code (e.g., A1, B2)
    string name;       // Item name
    string category;   // Item category (Drink, Snack, Hot Drink)
    double price;      // Price of the item
    int stock;         // Available quantity

    Item(string c, string n, string cat, double p, int s)
        : code(c), name(n), category(cat), price(p), stock(s) {}
};

// Function to display all items in vending machine menu
void displayMenu(const vector<Item>& items) {
    cout << "\n===== VENDING MACHINE MENU =====\n";
    cout << left << setw(8) << "Code" << setw(15) << "Item"
         << setw(12) << "Category" << setw(8) << "Price" << setw(6) << "Stock\n";
    cout << "-----------------------------------------------\n";
    for (const auto& item : items) {
        cout << left << setw(8) << item.code
             << setw(15) << item.name
             << setw(12) << item.category
             << setw(8) << fixed << setprecision(2) << item.price
             << setw(6) << item.stock << "\n";
    }
    cout << "-----------------------------------------------\n";
}

// Search for an item by code, return index or -1 if not found
int findItem(const vector<Item>& items, const string& code) {
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i].code == code) {
            return i;
        }
    }
    return -1;  // Item not found
}

// Input validation for money
double getValidMoney() {
    double money;
    while (true) {
        cin >> money;
        if (cin.fail() || money < 0) {
            cout << "Invalid amount. Please enter a valid number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            return money;
        }
    }
}

int main() {
    // Initialize vending machine items
    vector<Item> items = {
        {"A1", "Coke", "Drink", 1.50, 5},
        {"A2", "Pepsi", "Drink", 1.40, 5},
        {"B1", "Chips", "Snack", 1.20, 5},
        {"B2", "Chocolate", "Snack", 2.00, 5},
        {"C1", "Coffee", "Hot Drink", 2.50, 3},
        {"C2", "Tea", "Hot Drink", 2.00, 3}
    };

    double balance = 0.0; // User’s current balance
    char more;            // To check if user wants another purchase

    cout << "===== Welcome to the Smart Vending Machine =====\n";
    cout << "Please insert money: $";
    balance += getValidMoney();   // Read initial balance
    cout << "Your current balance: $" << fixed << setprecision(2) << balance << "\n";
   // Main purchase loop
    do {
        displayMenu(items);  // Show items to user
        cout << "Enter the code of the item you want: ";
        string code;
        cin >> code;

        int index = findItem(items, code);
        if (index == -1) {
            cout << "Invalid code. Please try again.\n";
        } else {
            Item& selected = items[index];
            if (selected.stock == 0) {
                cout << "Sorry, " << selected.name << " is out of stock.\n";
            } else if (balance < selected.price) {
                cout << "Insufficient funds! " << selected.name << " costs $"
                     << selected.price << " but you have only $" << balance << ".\n";
            } else {
                 // Process purchase
                balance -= selected.price;
                selected.stock--;
                cout << "Dispensing " << selected.name << " ... Enjoy!\n";
                cout << "Remaining balance: $" << balance << "\n";
                
                // Suggest item for hot drinks
                if (selected.category == "Hot Drink") {
                    cout << "Would you like biscuits with your " << selected.name
                         << "? (Suggested item: B1 Chips)\n";
                }
            }
        }
        // Ask if user wants to buy more
        cout << "Would you like to buy another item? (y/n): ";
        cin >> more;

    } while (more == 'y' || more == 'Y');
    
    // End session, return change
    cout << "\nReturning change: $" << fixed << setprecision(2) << balance << "\n";
    cout << "Thank you for using the Vending Machine!\n";

    return 0;
}
