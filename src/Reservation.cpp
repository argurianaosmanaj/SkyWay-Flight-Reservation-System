#include "../include/Reservation.h"
#include <cmath>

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