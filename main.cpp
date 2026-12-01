#include <iostream>
#include <iomanip>
#include <cstring>

using namespace std;

// Module 2: Event details ke liye Structure
struct BanquetEvent {
    char eventName[60];
    char clientName[50];
    char eventDate[20];
    int guestCount;
};

// Module 10: Generic calculation ke liye Function Templates
template <typename T>
T getHigherValue(T a, T b) {
    return (a > b) ? a : b;
}

template <typename T>
T applyDiscount(T amount, double discountPercent) {
    return amount - (amount * (discountPercent / 100.0));
}

// Module 3 & Module 7: Menu item class with const members and const methods
class BanquetMenuItem {
private:
    int itemId;
    char name[40];
    char category[20];
    double ratePerGuest;
    const double serviceChargePercent;

public:
    BanquetMenuItem()
        : itemId(0), ratePerGuest(0.0), serviceChargePercent(10.0) {
        strcpy(name, "Default Item");
        strcpy(category, "General");
    }

    BanquetMenuItem(int id, const char* itemName, const char* itemCategory, double rate)
        : itemId(id), ratePerGuest(rate), serviceChargePercent(10.0) {
        strncpy(name, itemName, sizeof(name) - 1);
        name[sizeof(name) - 1] = '\0';

        strncpy(category, itemCategory, sizeof(category) - 1);
        category[sizeof(category) - 1] = '\0';
    }

    int getId() const {
        return itemId;
    }

    const char* getName() const {
        return name;
    }

    const char* getCategory() const {
        return category;
    }

    double getRatePerGuest() const {
        return ratePerGuest;
    }

    double getSubtotal(int guests) const {
        return ratePerGuest * guests;
    }

    double getTotalWithService(int guests) const {
        double sub = getSubtotal(guests);
        return sub + (sub * (serviceChargePercent / 100.0));
    }
};

void printBanner() {
    cout << "====================================================================\n";
    cout << "               ROYAL ORCHID HOTEL - BANQUET COSTING                 \n";
    cout << "                   Project ID: P224 (C++ OOP)                       \n";
    cout << "====================================================================\n";
}

void displayMenu(const BanquetMenuItem menu[], int count) {
    cout << "\n==================== BANQUET MENU (PER GUEST) ====================\n";
    cout << left
         << setw(8)  << "ID"
         << setw(26) << "Dish / Package Name"
         << setw(16) << "Category"
         << right
         << setw(12) << "Rate (Rs.)" << "\n";
    cout << "------------------------------------------------------------------\n";

    for (int i = 0; i < count; i++) {
        cout << left
             << setw(8)  << menu[i].getId()
             << setw(26) << menu[i].getName()
             << setw(16) << menu[i].getCategory()
             << right
             << setw(12) << fixed << setprecision(2) << menu[i].getRatePerGuest() << "\n";
    }
    cout << "==================================================================\n";
    cout << "* Note: 10% Banquet Service Charge applies on item subtotal.\n";
}

int main() {
    printBanner();

    const int MENU_COUNT = 8;

    // Module 4: Array of objects (no STL containers)
    BanquetMenuItem menu[MENU_COUNT] = {
        BanquetMenuItem(101, "Royal Veg Platter",      "Starter",     350.00),
        BanquetMenuItem(102, "Tandoori Tikka Assort.",   "Starter",     420.00),
        BanquetMenuItem(103, "Grand Royal Buffet",       "Main Course", 780.00),
        BanquetMenuItem(104, "Executive Banquet Meal",   "Main Course", 620.00),
        BanquetMenuItem(105, "Nawabi Biryani & Kebabs",  "Main Course", 560.00),
        BanquetMenuItem(106, "Shahi Dessert Counter",    "Dessert",     250.00),
        BanquetMenuItem(107, "Live Gelato & Pastry Bar", "Dessert",     310.00),
        BanquetMenuItem(108, "Mocktail & Welcome Drink", "Beverage",    180.00)
    };

    BanquetEvent event;

    cout << "\nEnter Client Name: ";
    cin.getline(event.clientName, 50);

    cout << "Enter Event Name (e.g., Birthday Party): ";
    cin.getline(event.eventName, 60);

    cout << "Enter Event Date (DD/MM/YYYY): ";
    cin.getline(event.eventDate, 20);

    cout << "Enter Number of Guests: ";
    cin >> event.guestCount;

    if (event.guestCount <= 0) {
        cout << "Invalid guest count. Defaulting to 1 guest.\n";
        event.guestCount = 1;
    }

    displayMenu(menu, MENU_COUNT);

    int itemChoices = 0;
    cout << "\nHow many menu items do you want to include (1 to " << MENU_COUNT << ")? ";
    cin >> itemChoices;

    if (itemChoices < 1) itemChoices = 1;
    if (itemChoices > MENU_COUNT) itemChoices = MENU_COUNT;

    int selectedIndices[MENU_COUNT];
    for (int i = 0; i < itemChoices; i++) {
        int inputId = 0;
        bool matched = false;

        cout << "Enter Item ID for selection #" << (i + 1) << ": ";
        cin >> inputId;

        for (int j = 0; j < MENU_COUNT; j++) {
            if (menu[j].getId() == inputId) {
                selectedIndices[i] = j;
                matched = true;
                break;
            }
        }

        if (!matched) {
            cout << "Item ID not found! Selecting default item (" << menu[0].getName() << ").\n";
            selectedIndices[i] = 0;
        }
    }

    double discountPercent = 0.0;
    cout << "Enter Discount Percentage (0 to 50): ";
    cin >> discountPercent;

    if (discountPercent < 0.0) discountPercent = 0.0;
    if (discountPercent > 50.0) discountPercent = 50.0;

    double totalBeforeDiscount = 0.0;
    double highestCostItem = 0.0;

    cout << "\n====================================================================\n";
    cout << "                    BANQUET COSTING SUMMARY                         \n";
    cout << "====================================================================\n";
    cout << "Client Name : " << event.clientName << "\n";
    cout << "Event Name  : " << event.eventName << "\n";
    cout << "Event Date  : " << event.eventDate << "\n";
    cout << "Guest Count : " << event.guestCount << "\n";
    cout << "--------------------------------------------------------------------\n";
    cout << left
         << setw(26) << "Selected Item"
         << right
         << setw(14) << "Subtotal"
         << setw(14) << "w/ 10% Svc"
         << setw(14) << "Per Guest" << "\n";
    cout << "--------------------------------------------------------------------\n";

    for (int i = 0; i < itemChoices; i++) {
        const BanquetMenuItem& selected = menu[selectedIndices[i]];
        double sub = selected.getSubtotal(event.guestCount);
        double withService = selected.getTotalWithService(event.guestCount);

        totalBeforeDiscount += withService;
        highestCostItem = getHigherValue(highestCostItem, withService);

        cout << left
             << setw(26) << selected.getName()
             << right
             << setw(14) << fixed << setprecision(2) << sub
             << setw(14) << fixed << setprecision(2) << withService
             << setw(14) << fixed << setprecision(2) << selected.getRatePerGuest() << "\n";
    }

    double discountAmount = totalBeforeDiscount - applyDiscount(totalBeforeDiscount, discountPercent);
    double finalPayable = applyDiscount(totalBeforeDiscount, discountPercent);

    cout << "--------------------------------------------------------------------\n";
    cout << left << setw(54) << "Highest Single-Item Cost (incl. 10% Service):"
         << right << setw(14) << fixed << setprecision(2) << highestCostItem << "\n";
    cout << left << setw(54) << "Total Before Discount (incl. 10% Service):"
         << right << setw(14) << fixed << setprecision(2) << totalBeforeDiscount << "\n";
    cout << left << setw(54) << "Discount Deducted:"
         << right << setw(14) << fixed << setprecision(2) << discountAmount << "\n";
    cout << "====================================================================\n";
    cout << left << setw(54) << "FINAL PAYABLE AMOUNT (Rs.):"
         << right << setw(14) << fixed << setprecision(2) << finalPayable << "\n";
    cout << "====================================================================\n";

    return 0;
}