#include "../include/Reservation.h"
#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

// Constructor
ReservationManager::ReservationManager() {
    nextReservationID = 1001;
}

// Restore saved reservations
void ReservationManager::restore(const Reservation& r) {
    reservations.push_back(r);

    if (r.reservationID >= nextReservationID) {
        nextReservationID = r.reservationID + 1;
    }
}

// Calculate ticket price based on travel class
double ReservationManager::calculatePrice(double base, TravelClass type) const {
    double factor = 1;

    if (type == TravelClass::BUSINESS) {
        factor = 1.5;
    }

    if (type == TravelClass::FIRST_CLASS) {
        factor = 2;
    }

    return round(base * factor * 100) / 100;
}

Reservation* ReservationManager::find(int id) {
    for (auto& r : reservations)
        if (r.reservationID == id) return &r;
    return nullptr;
}

// The menu will check passenger and flight records before booking.
int ReservationManager::bookFlight(int passengerID, int flightID,
                                   double base, TravelClass type) {
    int choice = static_cast<int>(type);
    if (passengerID <= 0 || flightID <= 0 || base <= 0 ||
        choice < 1 || choice > 3) return -1;

    double price = calculatePrice(base, type);
    int id = nextReservationID++;
    reservations.push_back({id, passengerID, flightID, type, price, true});
    return id;
}

bool ReservationManager::cancelReservation(int id) {
    Reservation* r = find(id);
    if (!r || !r->active) return false;
    r->active = false;
    return true;
}

void ReservationManager::displayTicket(int id) {
    Reservation* r = find(id);
    if (!r) {
        cout << "Reservation not found." << endl;
        return;
    }
    if (!r->active) {
        cout << "Cancelled ticket." << endl;
        return;
    }
    cout << "SKYWAY | Ticket " << r->reservationID << endl
         << "Passenger ID: " << r->passengerID << endl
         << "Flight ID: " << r->flightID << endl;
    if (r->travelClass == TravelClass::ECONOMY) cout << "Economy";
    if (r->travelClass == TravelClass::BUSINESS) cout << "Business";
    if (r->travelClass == TravelClass::FIRST_CLASS) cout << "First Class";
    cout << " | " << fixed << setprecision(2) << r->totalPrice << " EUR" << endl;
}
