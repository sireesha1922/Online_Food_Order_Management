#include <iostream>
#include <string>
#include <sstream>
using namespace std;

// ---------------- FOOD ITEM BASE CLASS ----------------
class FoodItem {
protected:
    string name;
    double price;

public:
    FoodItem(string n, double p) : name(n), price(p) {}
    virtual ~FoodItem() {}

    string getName() { return name; }
    double getPrice() { return price; }

    virtual void display() {
        cout << name << " - Rs. " << price << endl;
    }
};

// ---------------- BIRYANI DERIVED CLASS ----------------
class Biryani : public FoodItem {
private:
    string type;

public:
    Biryani(string n, double p, string t) : FoodItem(n, p), type(t) {}

    void display() override {
        cout << type << " " << name << " - Rs. " << price << endl;
    }
};

// ---------------- RESTAURANT MENU ----------------
class Restaurant {
public:
    FoodItem* menu[20];
    int count = 0;

    void addItem(FoodItem* item) {
        menu[count++] = item;
    }

    void displayMenu() {
        cout << "\n--- Welcome to The C++ Dhaba ---\n";
        cout << "--- MENU ---\n";
        for (int i = 0; i < count; i++) {
            cout << i + 1 << ". ";
            menu[i]->display();
        }
        cout << "---------------------------------\n";
    }

    FoodItem* getItem(int index) {
        if (index >= 0 && index < count)
            return menu[index];
        return nullptr;
    }
};

// ---------------- CART ----------------
class Cart {
public:
    FoodItem* items[20];
    int itemCount = 0;

    void addItem(FoodItem* item) {
        if (item != nullptr && itemCount < 20) {
            items[itemCount++] = item;
        }
    }

    void displayCart() {
        cout << "\n--- YOUR CART ---\n";
        for (int i = 0; i < itemCount; i++) {
            cout << i + 1 << ". ";
            items[i]->display();
        }
    }

    double getTotal() {
        double total = 0;
        for (int i = 0; i < itemCount; i++)
            total += items[i]->getPrice();
        return total;
    }
};

// ---------------- MAIN PROGRAM ----------------
int main() {
    Restaurant restaurant;
    Cart cart;

    string name, number;

    cout << "Enter Your Name :   ";
    getline(cin, name);

    cout << "Enter your mobile number :\t";
    getline(cin, number);

    // Adding menu items
    restaurant.addItem(new Biryani("Biryani", 250, "Chicken"));
    restaurant.addItem(new Biryani("Biryani", 300, "Mutton"));
    restaurant.addItem(new FoodItem("Butter Chicken", 280));
    restaurant.addItem(new Biryani("Biryani", 200, "Vegetable"));
    restaurant.addItem(new FoodItem("Paneer Tikka", 240));
    restaurant.addItem(new FoodItem("Masala Dosa", 150));
    restaurant.addItem(new FoodItem("Idli (2 pcs)", 80));
    restaurant.addItem(new FoodItem("Butter Naan", 40));
    restaurant.addItem(new FoodItem("Roti", 20));

    restaurant.displayMenu();

    cout << "Enter item numbers to add to cart separated by spaces (e.g., 1 5 8 9 4): ";
    string line;
    getline(cin, line); // read the whole line of numbers
    stringstream ss(line);
    int itemNum;

    while (ss >> itemNum) {
        if (itemNum >= 1 && itemNum <= restaurant.count) {
            cart.addItem(restaurant.getItem(itemNum - 1));
        } else {
            cout << "Invalid item number: " << itemNum << endl;
        }
    }

    // Display final bill
    cout << "\n\n\tFinal Bill\n\n";
    cout << "Customer Name : " << name << "\n";
    cout << "Customer Number : " << number << "\n";

    cart.displayCart();
    cout << "-----------------\n";
    cout << "Total: Rs. " << cart.getTotal() << "\n\n";

    cout << "Order placed successfully!\nThank you!\n";

    return 0;
}