#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int TABLE_SIZE = 10;

class Book {
public:
    int id;
    string title;
    string author;
    bool occupied;

    Book() {
        id = 0;
        title = "";
        author = "";
        occupied = false;
    }
};

class BookHashTable {
private:
    Book table[TABLE_SIZE];

    int hashFunction(int bookId) {
        return bookId % TABLE_SIZE;
    }

public:
    void insertBook(int id, string title, string author) {
        int index = hashFunction(id);
        int start = index;

        cout << "Inserting Book " << id << " (" << title << ")  -> hash index = " << index;

        while (table[index].occupied) {
            cout << "\n   Collision at index " << index << ", trying next slot...";
            index = (index + 1) % TABLE_SIZE;

            if (index == start) {
                cout << "\n   Hash table is full. Cannot insert book " << id << endl;
                return;
            }
        }

        table[index].id = id;
        table[index].title = title;
        table[index].author = author;
        table[index].occupied = true;

        cout << "\n   Stored at index " << index << endl;
    }

    void display() {
        cout << "\n====================== FINAL HASH TABLE (Books) ======================\n";
        cout << left << setw(8) << "Index" << setw(10) << "Book ID"
             << setw(26) << "Title" << setw(15) << "Author" << endl;
        cout << "----------------------------------------------------------------------\n";

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << left << setw(8) << i;
            if (table[i].occupied) {
                cout << setw(10) << table[i].id
                     << setw(26) << table[i].title
                     << setw(15) << table[i].author << endl;
            } else {
                cout << "-- Empty --" << endl;
            }
        }
        cout << "======================================================================\n";
    }
};

int main() {
    BookHashTable library;

    library.insertBook(301, "Data Structures",         "Mark Allen");
    library.insertBook(311, "C++ Programming",         "Bjarne");
    library.insertBook(321, "Database Systems",        "Elmasri");
    library.insertBook(305, "Computer Networks",       "Tanenbaum");
    library.insertBook(315, "Operating Systems",       "Galvin");
    library.insertBook(308, "Artificial Intelligence", "Russell");

    library.display();
    return 0;
}
