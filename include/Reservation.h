#pragma once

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