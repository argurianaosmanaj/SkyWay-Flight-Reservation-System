#include "../include/Passenger.h"
#include "../include/Input.h"
using namespace std;

const Passenger* findPassenger(const vector<Passenger>& people, int id) {
    for (const auto& p : people)
        if (p.passengerID == id) return &p;
    return nullptr;
}

void managePassengers(vector<Passenger>& people) {
    while (true) {
        int option = number<int>("1 List | 2 Search | 3 Register | 0 Back: ", 0, 3);
        if (option == 0) return;
        if (option == 1 || option == 2) {
            string key;
            if (option == 2) key = field("ID, first or last name: ");
            bool found = false;
            for (const auto& p : people) {
                if (option == 1 || key == to_string(p.passengerID) ||
                    key == p.firstName || key == p.lastName) {
                    cout << p.passengerID << " | " << p.firstName << " "
                         << p.lastName << " | " << p.age << " | "
                         << p.email << " | " << p.phoneNumber << endl;
                    found = true;
                }
            }
            if (!found) cout << "No passengers found." << endl;
        } else {
            Passenger p{};
            p.firstName = field("First name: ");
            p.lastName = field("Last name: ");
            p.age = number<int>("Age: ", 1, 120);
            p.email = field("Email: ");
            if (p.email.find('@') == string::npos) {
                cout << "Invalid email." << endl;
                continue;
            }
            p.passengerID = 1;
            bool duplicate = false;
            for (const auto& old : people) {
                if (old.email == p.email) {
                    cout << "Already registered. ID: " << old.passengerID << endl;
                    duplicate = true;
                    break;
                }
                if (old.passengerID >= p.passengerID)
                    p.passengerID = old.passengerID + 1;
            }
            if (duplicate) continue;
            p.phoneNumber = field("Phone: ");
            people.push_back(p);
            cout << "Passenger ID: " << p.passengerID << endl;
        }
    }
}
