#pragma once
#include "Flight.h"
#include "Passenger.h"
#include "Reservation.h"

bool loadData(std::vector<Flight>& flights, std::vector<Passenger>& people,
              ReservationManager& manager);
bool saveData(const std::vector<Flight>& flights, const std::vector<Passenger>& people,
              const std::vector<Reservation>& reservations);