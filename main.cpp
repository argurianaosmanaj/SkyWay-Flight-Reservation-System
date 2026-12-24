#include <iostream>
#include <iomanip>
#include "include/Input.h"
#include "include/Reservation.h"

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
    cout << "Demo: options 3, 4, 5 and 0. Data resets on exit.\n";
}

// The demo has one route until flight records are available.
const char demoRoute[] = "Prishtina to Vienna";

bool checkReservation(const ReservationManager& manager, int id) {
    for (const auto& r : manager.all()) {
        if (r.reservationID == id) {
            if (r.active) return true;
            cout << "Cancelled ticket.\n";
            return false;
        }
    }
    cout << "Reservation not found.\n";
    return false;
}

bool showDemoTicket(ReservationManager& manager, int id) {
    if (!checkReservation(manager, id)) return false;
    manager.displayTicket(id);
    cout << "Route: " << demoRoute << '\n';
    return true;
}

// Temporary example until the flight and passenger modules are integrated.
void bookDemo(ReservationManager& manager) {
    for (const auto& r : manager.all()) {
        if (r.flightID == 101 && r.active) {
            cout << "Flight 101 is full.\n";
            return;
        }
    }

    cout << demoRoute << " | Flight 101 | Passenger 1 | One seat\n";
    int choice = number<int>("1 Economy | 2 Business | 3 First Class: ", 1, 3);
    TravelClass type = static_cast<TravelClass>(choice);
    double base = 80.0;
    cout << "Total: " << manager.calculatePrice(base, type) << " EUR\n";
    if (number<int>("Confirm? 1 Yes | 0 No: ", 0, 1) == 0) {
        cout << "Booking skipped.\n";
        return;
    }

    int id = manager.bookFlight(1, 101, base, type);
    if (id < 0) cout << "Booking failed.\n";
    else showDemoTicket(manager, id);
}

int main() {
    ReservationManager manager;
    cout << fixed << setprecision(2);
    try {
        while (true) {
            displayMenu();
            int choice = number<int>("Enter your choice: ", 0, 7);
            switch (choice) {
                case 3:
                    bookDemo(manager);
                    break;
                case 4: {
                    int id = number<int>("Reservation ID: ", 1, 999999999);
                    if (!showDemoTicket(manager, id)) break;
                    if (number<int>("Cancel? 1 Yes | 0 No: ", 0, 1) == 0) break;
                    if (manager.cancelReservation(id))
                        cout << "Reservation cancelled.\n";
                    else
                        cout << "Unknown or already cancelled reservation.\n";
                    break;
                }
                case 5:
                    showDemoTicket(manager, number<int>("Reservation ID: ", 1, 999999999));
                    break;
                case 0:
                    cout << "Thank you for choosing SkyWay!\n";
                    return 0;
                default:
                    cout << "This module is still in development.\n";
            }
        }
    } catch (const runtime_error&) {
        if (!cin.eof()) return 1;
    }
    return 0;
}
