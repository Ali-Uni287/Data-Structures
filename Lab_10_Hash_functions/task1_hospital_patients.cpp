#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int TABLE_SIZE = 10;

class Patient {
public:
    int id;
    string name;
    string disease;
    bool occupied;

    Patient() {
        id = 0;
        name = "";
        disease = "";
        occupied = false;
    }
};

class PatientHashTable {
private:
    Patient table[TABLE_SIZE];

    int hashFunction(int patientId) {
        return patientId % TABLE_SIZE;
    }

public:
    void insertPatient(int id, string name, string disease) {
        int index = hashFunction(id);
        int start = index;

        cout << "Inserting ID " << id << " (" << name << ")  -> hash index = " << index;

        while (table[index].occupied) {
            cout << "\n   Collision at index " << index << ", trying next slot...";
            index = (index + 1) % TABLE_SIZE;

            if (index == start) {
                cout << "\n   Hash table is full. Cannot insert patient " << id << endl;
                return;
            }
        }

        table[index].id = id;
        table[index].name = name;
        table[index].disease = disease;
        table[index].occupied = true;

        cout << "\n   Stored at index " << index << endl;
    }

    void display() {
        cout << "\n================ FINAL HASH TABLE (Patients) ================\n";
        cout << left << setw(8) << "Index" << setw(12) << "Patient ID"
             << setw(15) << "Name" << setw(12) << "Disease" << endl;
        cout << "-------------------------------------------------------------\n";

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << left << setw(8) << i;
            if (table[i].occupied) {
                cout << setw(12) << table[i].id
                     << setw(15) << table[i].name
                     << setw(12) << table[i].disease << endl;
            } else {
                cout << "-- Empty --" << endl;
            }
        }
        cout << "=============================================================\n";
    }
};

int main() {
    PatientHashTable hospital;

    hospital.insertPatient(201, "Ahmed",  "Fever");
    hospital.insertPatient(211, "Sara",   "Flu");
    hospital.insertPatient(221, "Ali",    "Diabetes");
    hospital.insertPatient(205, "Hassan", "Allergy");
    hospital.insertPatient(215, "Ayesha", "Asthma");
    hospital.insertPatient(208, "Bilal",  "Fever");

    hospital.display();
    return 0;
}
