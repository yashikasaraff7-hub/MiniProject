#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

class Product {
public:
    int id;
    string name;
    double price;

    Product() : id(0), name(""), price(0.0) {} 
    Product(int i, string n, double p) : id(i), name(n), price(p) {}
};

struct CartItem {
    Product product;
    int quantity;
};

class ShoppingCart {
private:
    vector<CartItem> items; 

public:
    void addItem(Product p, int qty) {
        items.push_back({p, qty});
        cout << "Added " << qty << " " << p.name << "(s) to cart.\n";
    }

    void displayCart() {
        if (items.empty()) {
            cout << "\nYour cart is empty.\n";
            return;
        }
        cout << "\n--- Current Cart ---\n";
        for (const auto& item : items) {
            cout << item.product.name << " x " << item.quantity 
                 << " - Rs." << (item.product.price * item.quantity) << endl;
        }
    }

    void checkout() {
        if (items.empty()) {
            cout << "Nothing to checkout!\n";
            return;
        }

        ofstream outFile("receipt.txt"); 
        double grandTotal = 0;

        if (outFile.is_open()) {
            outFile << "--- FINAL RECEIPT ---\n";
            for (const auto& item : items) {
                double subtotal = item.product.price * item.quantity;
                outFile << item.product.name << " x " << item.quantity 
                        << " = Rs." << subtotal << "\n";
                grandTotal += subtotal;
            }
            outFile << "---------------------\n";
            outFile << "TOTAL AMOUNT: Rs." << grandTotal << "\n";
            outFile.close();
            cout << "Checkout complete. Receipt saved to 'receipt.txt'.\n";
            items.clear(); 
        } else {
            cout << "Error: Could not save receipt file.\n";
        }
    }
};

int main() {
    vector<Product> catalog;
    ifstream inFile("products.txt");

    if (inFile.is_open()) {
        int id; string name; double price;
        while (inFile >> id >> name >> price) {
            catalog.push_back(Product(id, name, price));
        }
        inFile.close();
    } else {
        catalog = { {1, "Laptop", 50000}, {2, "Mouse", 500}, {3, "Keyboard", 1500} };
    }

    ShoppingCart myCart;
    int choice;

    while (true) {
        cout << "\n1. Add Item\n2. View Cart\n3. Checkout\n4. Exit\nChoice: ";
        if (!(cin >> choice)) break; 

        if (choice == 1) {
            cout << "\n--- Catalog ---\n";
            for (const auto& p : catalog) 
                cout << p.id << ". " << p.name << " (Rs." << p.price << ")\n";
            
            int id, qty;
            cout << "Enter Product ID: "; cin >> id;
            cout << "Enter Quantity: "; cin >> qty;

            bool found = false;
            for (const auto& p : catalog) {
                if (p.id == id) {
                    myCart.addItem(p, qty);
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Product not found!\n";

        } else if (choice == 2) {
            myCart.displayCart();
        } else if (choice == 3) {
            myCart.checkout();
        } else if (choice == 4) {
            break;
        } else {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
