#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int TABLE_SIZE = 10;

class Registration {
public:
    int id;
    string studentName;
    string courseCode;
    bool occupied;

    Registration() {
        id = 0;
        studentName = "";
        courseCode = "";
        occupied = false;
    }
};

class RegistrationHashTable {
private:
    Registration table[TABLE_SIZE];

    int hashFunction(int regId) {
        return regId % TABLE_SIZE;
    }

public:
    void insertRegistration(int id, string studentName, string courseCode) {
        int index = hashFunction(id);
        int start = index;

        cout << "Inserting Reg ID " << id << " (" << studentName << ")  -> hash index = " << index;

        while (table[index].occupied) {
            cout << "\n   Collision at index " << index << ", trying next slot...";
            index = (index + 1) % TABLE_SIZE;

            if (index == start) {
                cout << "\n   Hash table is full. Cannot insert registration " << id << endl;
                return;
            }
        }

        table[index].id = id;
        table[index].studentName = studentName;
        table[index].courseCode = courseCode;
        table[index].occupied = true;

        cout << "\n   Stored at index " << index << endl;
    }

    void display() {
        cout << "\n============ FINAL HASH TABLE (Course Registrations) ============\n";
        cout << left << setw(8) << "Index" << setw(10) << "Reg ID"
             << setw(15) << "Student" << setw(12) << "Course" << endl;
        cout << "-----------------------------------------------------------------\n";

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << left << setw(8) << i;
            if (table[i].occupied) {
                cout << setw(10) << table[i].id
                     << setw(15) << table[i].studentName
                     << setw(12) << table[i].courseCode << endl;
            } else {
                cout << "-- Empty --" << endl;
            }
        }
        cout << "=================================================================\n";
    }
};

int main() {
    RegistrationHashTable university;

    university.insertRegistration(401, "Usman",  "CS101");
    university.insertRegistration(411, "Fatima", "AI201");
    university.insertRegistration(421, "Hamza",  "SE301");
    university.insertRegistration(406, "Zain",   "CS102");
    university.insertRegistration(416, "Maryam", "AI202");
    university.insertRegistration(426, "Hassan", "SE302");
    university.insertRegistration(408, "Ayesha", "CS103");

    university.display();
    return 0;
}
