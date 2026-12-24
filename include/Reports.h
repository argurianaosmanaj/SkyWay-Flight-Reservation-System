#pragma once
#include <vector>
#include "Reservation.h"

struct Flight;
struct Passenger;


void displayReports(const std::vector<Flight> &flights,
                    const std::vector<Passenger> &people,
                    const std::vector<Reservation> &reservations);