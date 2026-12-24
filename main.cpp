#include <iostream>
#include <iomanip>
#include "include/Input.h"
#include "include/Reservation.h"

#include "include/FileManager.h"
#include "include/Reports.h"
using namespace std;

// Display the main menu
void displayMenu() {
    cout << "\n========================================\n";
    cout << "                SKYWAY                  \n";
    cout << "       Flight Reservation System        \n";
    cout << "========================================\n";
    cout << "  1. Manage Flights                     \n";
    cout << "  2. Manage Passengers                  \n";
    cout << "  3. Book a Flight                      \n";
    cout << "  4. Cancel Reservation                 \n";
    cout << "  5. View Ticket                        \n";
    cout << "  6. Available Flights                  \n";
    cout << "  7. Reports and Statistics             \n";
    cout << "  0. Exit                               \n";
    cout << "========================================\n";
}

bool showTicket(ReservationManager& manager, const vector<Flight>& flights,
                const vector<Passenger>& people, int id) {
    manager.displayTicket(id);
    for (const auto& r : manager.all()) {
        if (r.reservationID != id || !r.active) continue;
        const auto* p = findPassenger(people, r.passengerID);
        if (p) cout << p->firstName << " " << p->lastName << endl;
        for (const auto& f : flights)
            if (f.flightID == r.flightID)
                cout << f.departure << " -> " << f.destination << " | "
                     << f.date << " " << f.time << endl;
        return true;
    }
    return false;
}

void book(ReservationManager& manager, vector<Flight>& flights,
          const vector<Passenger>& people) {
    if (people.empty() || flights.empty()) {
        cout << "Add a flight (1) and a passenger (2) first.\n";
        return;
    }
    int passenger = number<int>("Passenger ID: ", 1, 999999999);
    if (!findPassenger(people, passenger)) {
        cout << "Passenger not found.\n";
        return;
    }
    displayFlights(flights, true);
    auto* f = findFlight(flights, number<int>("Flight ID: ", 1, 999999999));
    if (!f || f->availableSeats <= 0) {
        cout << "Flight not found or full.\n";
        return;
    }
    int choice = number<int>("1 Economy | 2 Business | 3 First Class: ", 1, 3);
    TravelClass type = static_cast<TravelClass>(choice);
    double base = f->price;
    cout << "Total: " << manager.calculatePrice(base, type) << " EUR\n";
    if (number<int>("Confirm? 1 Yes | 0 No: ", 0, 1) == 0) {
        cout << "Booking skipped.\n";
        return;
    }

    int id = manager.bookFlight(passenger, f->flightID, base, type);
    if (id < 0) cout << "Booking failed.\n";
    else {
        --f->availableSeats;
        showTicket(manager, flights, people, id);
    }
}

int main() {
    ReservationManager manager;
    vector<Flight> flights;
    vector<Passenger> people;
    if (!loadData(flights, people, manager)) {
        cerr << "Cannot load data. Check the data folder. Files left unchanged.\n";
        return 1;
    }
    cout << fixed << setprecision(2);
    try {
        while (true) {
            displayMenu();
            int choice = number<int>("Enter your choice: ", 0, 7);
            if (choice == 0) break;
            switch (choice) {
                case 1: manageFlights(flights); break;
                case 2: managePassengers(people); break;
                case 3: book(manager, flights, people); break;
                case 4: {
                    int id = number<int>("Reservation ID: ", 1, 999999999);
                    if (!showTicket(manager, flights, people, id)) break;
                    if (!number<int>("Cancel? 1 Yes | 0 No: ", 0, 1)) break;
                    for (const auto& r : manager.all()) {
                        if (r.reservationID != id) continue;
                        auto* f = findFlight(flights, r.flightID);
                        if (f && manager.cancelReservation(id)) {
                            ++f->availableSeats;
                            cout << "Reservation cancelled.\n";
                        }
                        break;
                    }
                    break;
                }
                case 5:
                    showTicket(manager, flights, people,
                               number<int>("Reservation ID: ", 1, 999999999));
                    break;
                case 6: displayFlights(flights, true); break;
                case 7: displayReports(flights, people, manager.all()); break;
            }
        }
    } catch (const runtime_error&) {
        if (!cin.eof()) return 1;
    }
    if (!saveData(flights, people, manager.all())) {
        cerr << "Could not save data.\n";
        return 1;
    }
    cout << "Data saved. Thank you for choosing SkyWay!\n";
}
