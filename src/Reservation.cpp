#include "../include/Reservation.h"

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