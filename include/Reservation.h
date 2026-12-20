#pragma once

#include <vector>

// Available travel classes
enum class TravelClass {
    ECONOMY = 1,
    BUSINESS = 2,
    FIRST_CLASS = 3
};

// Stores reservation information
struct Reservation {
    int reservationID;
    int passengerID;
    int flightID;
    TravelClass travelClass;
    double totalPrice;
    bool active;
};

// Manages flight reservations
class ReservationManager {
private:
    std::vector<Reservation> reservations;
    int nextReservationID;
    Reservation* find(int id);

public:
    ReservationManager();

    double calculatePrice(double base, TravelClass type) const;

    int bookFlight(int passengerID, int flightID, double base, TravelClass type);
    bool cancelReservation(int id);
    void displayTicket(int id);

    void restore(const Reservation& r);

    const std::vector<Reservation>& all() const {
        return reservations;
    }
};
