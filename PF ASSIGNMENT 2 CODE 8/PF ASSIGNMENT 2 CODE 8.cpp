
#include <cassert>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Patient {
    int id;
    string name;
    int age;
    double fee;
};

int findPatient(const vector<Patient>& v, int id) {
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].id == id) return static_cast<int>(i);
    return -1;
}
double totalFees(const vector<Patient>& v) {
    double total = 0;
    for (const Patient& p : v) total += p.fee;
    return total;
}
void printRow(const Patient& p) {
    cout << left << setw(4) << p.id << setw(10) << p.name << setw(5) << p.age << p.fee << '\n';
}

int main() {
    vector<Patient> test = { { 1, "A", 20, 500 },{ 2, "B", 30, 800 },{ 3, "C", 40, 300 } };
    assert(totalFees(test) == 1600);

    vector<Patient> patients;
    int choice;
    do {
        cout << "1 Add 2 Show 3 Search 4 Report 0 Exit: ";
        if (!(cin >> choice)) return 1;
        if (choice == 1) {
            Patient p;
            cout << "Name: ";
            getline(cin >> ws, p.name);
            cout << "Age: ";
            if (!(cin >> p.age)) return 1;
            cout << "Fee: ";
            if (!(cin >> p.fee)) return 1;
            if (p.age < 0 || p.age > 120 || p.fee < 0) {
                cout << "Rejected: invalid age or fee\n";
                continue;
            }
            p.id = static_cast<int>(patients.size()) + 1;
            patients.push_back(p);
            cout << "Added with ID " << p.id << '\n';
        }
        else if (choice == 2) {
            if (patients.empty()) cout << "No patients\n";
            for (const Patient& p : patients) {
                for (int i = 0; i < 26; i++) cout << '-';
                cout << '\n';
                printRow(p);
            }
        }
        else if (choice == 3) {
            int id;
            cout << "ID: ";
            if (!(cin >> id)) return 1;
            int i = findPatient(patients, id);
            if (i == -1) cout << "Not found\n";
            else printRow(patients[i]);
        }
        else if (choice == 4) {
            cout << "Total fees: " << totalFees(patients) << '\n';
            if (!patients.empty()) {
                size_t oldest = 0;
                for (size_t i = 1; i < patients.size(); i++)
                    if (patients[i].age > patients[oldest].age) oldest = i;
                cout << "Oldest: " << patients[oldest].name << '\n';
            }
        }
        else if (choice != 0) {
            cout << "Invalid choice\n";
        }
    } while (choice != 0);
}