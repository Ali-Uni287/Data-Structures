#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int TABLE_SIZE = 10;

class Order {
public:
    int id;
    string customerName;
    string productName;
    bool occupied;

    Order() {
        id = 0;
        customerName = "";
        productName = "";
        occupied = false;
    }
};

class OrderHashTable {
private:
    Order table[TABLE_SIZE];

    int hashFunction(int orderId) {
        return orderId % TABLE_SIZE;
    }

public:
    void insertOrder(int id, string customerName, string productName) {
        int index = hashFunction(id);
        int start = index;

        cout << "Inserting Order " << id << " (" << customerName << ")  -> hash index = " << index;

        while (table[index].occupied) {
            cout << "\n   Collision at index " << index << ", trying next slot...";
            index = (index + 1) % TABLE_SIZE;

            if (index == start) {
                cout << "\n   Hash table is full. Cannot insert order " << id << endl;
                return;
            }
        }

        table[index].id = id;
        table[index].customerName = customerName;
        table[index].productName = productName;
        table[index].occupied = true;

        cout << "\n   Stored at index " << index << endl;
    }

    void display() {
        cout << "\n============== FINAL HASH TABLE (Orders) ==============\n";
        cout << left << setw(8) << "Index" << setw(10) << "Order ID"
             << setw(15) << "Customer" << setw(14) << "Product" << endl;
        cout << "-------------------------------------------------------\n";

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << left << setw(8) << i;
            if (table[i].occupied) {
                cout << setw(10) << table[i].id
                     << setw(15) << table[i].customerName
                     << setw(14) << table[i].productName << endl;
            } else {
                cout << "-- Empty --" << endl;
            }
        }
        cout << "=======================================================\n";
    }
};

int main() {
    OrderHashTable shop;

    shop.insertOrder(501, "Ali",    "Laptop");
    shop.insertOrder(511, "Ahmed",  "Mobile");
    shop.insertOrder(521, "Sara",   "Headphones");
    shop.insertOrder(506, "Bilal",  "Keyboard");
    shop.insertOrder(516, "Ayesha", "Mouse");
    shop.insertOrder(526, "Hassan", "Monitor");
    shop.insertOrder(508, "Fatima", "Printer");
    shop.insertOrder(518, "Usman",  "Tablet");

    shop.display();
    return 0;
}
