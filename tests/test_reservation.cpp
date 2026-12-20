#include "../include/Reservation.h"
#include <cassert>
#include <iostream>

int main() {
    ReservationManager manager;
    assert(manager.calculatePrice(80, TravelClass::ECONOMY) == 80);
    assert(manager.calculatePrice(80, TravelClass::BUSINESS) == 120);
    assert(manager.calculatePrice(80, TravelClass::FIRST_CLASS) == 160);

    // Invalid bookings must not use up an ID.
    int invalid = manager.bookFlight(0, 101, 80, TravelClass::ECONOMY);
    assert(invalid == -1 && manager.all().empty());

    int id = manager.bookFlight(1, 101, 80, TravelClass::BUSINESS);
    assert(id == 1001 && manager.all().size() == 1);
    assert(manager.all().front().totalPrice == 120);
    assert(manager.all().front().active);

    bool cancelled = manager.cancelReservation(id);
    bool repeated = manager.cancelReservation(id);
    bool unknown = manager.cancelReservation(999);
    assert(cancelled && !repeated && !unknown);
    assert(!manager.all().front().active);

    // Loading older records last must not lower the next ID.
    ReservationManager restored;
    restored.restore({1008, 2, 102, TravelClass::ECONOMY, 90, true});
    restored.restore(manager.all().front());
    int next = restored.bookFlight(3, 103, 80, TravelClass::FIRST_CLASS);
    assert(next == 1009);
    std::cout << "Reservation tests passed.\n";
}
