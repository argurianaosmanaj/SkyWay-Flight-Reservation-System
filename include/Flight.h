#pragma once
#include <string>
#include <vector>

struct Flight {
    int flightID;
    std::string departure, destination, date, time;
    double price;
    int totalSeats, availableSeats;
};

Flight* findFlight(std::vector<Flight>& flights, int id);
void displayFlights(const std::vector<Flight>& flights, bool onlyFree);
void manageFlights(std::vector<Flight>& flights);
#include "../include/Flight.h"
#include "../include/Input.h"
using namespace std;

Flight* findFlight(vector<Flight>& flights, int id) {
    for (auto& f : flights)
        if (f.flightID == id) return &f;
    return nullptr;
}

void showFlight(const Flight& f) {
    cout << f.flightID << " | " << f.departure << " -> " << f.destination
         << " | " << f.date << " " << f.time << " | " << f.price
         << " EUR | Free seats: " << f.availableSeats << endl;
}

void displayFlights(const vector<Flight>& flights, bool onlyFree) {
    bool found = false;
    for (const auto& f : flights) {
        if (onlyFree && f.availableSeats == 0) continue;
        showFlight(f);
        found = true;
    }
    if (!found) cout << "No flights found." << endl;
}

void manageFlights(vector<Flight>& flights) {
    while (true) {
        int option = number<int>("1 List | 2 Search | 3 Add | 0 Back: ", 0, 3);
        if (option == 0) return;
        if (option == 1) displayFlights(flights, false);
        if (option == 2) {
            string key = field("Flight ID or destination: ");
            bool found = false;
            for (const auto& f : flights) {
                if (key == to_string(f.flightID) || key == f.destination) {
                    showFlight(f);
                    found = true;
                }
            }
            if (!found) cout << "No match." << endl;
        }
        if (option == 3) {
            Flight f{};
            f.flightID = 101;
            for (const auto& old : flights)
                if (old.flightID >= f.flightID) f.flightID = old.flightID + 1;
            f.departure = field("From: ");
            f.destination = field("To: ");
            f.date = field("Date (DD/MM/YYYY): ");
            f.time = field("Time (HH:MM): ");
            f.price = number<double>("Price in EUR: ", 0.01, 1000000);
            f.totalSeats = number<int>("Capacity: ", 1, 1000);
            f.availableSeats = f.totalSeats;
            flights.push_back(f);
            showFlight(f);
        }
    }
}