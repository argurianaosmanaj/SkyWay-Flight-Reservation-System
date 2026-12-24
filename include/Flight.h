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
