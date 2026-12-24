#include "../include/FileManager.h"
#include <fstream>
#include <iomanip>
using namespace std;

bool saveData(const vector<Flight>& flights, const vector<Passenger>& people,
              const vector<Reservation>& reservations) {
    ofstream a("data/flights.txt"), b("data/passengers.txt"), c("data/reservations.txt");

    if (!a || !b || !c) return false;

    a << setprecision(17);

    for (const auto& f : flights)
        a << f.flightID << ' ' << quoted(f.departure) << ' ' << quoted(f.destination)
          << ' ' << quoted(f.date) << ' ' << quoted(f.time) << ' ' << f.price
          << ' ' << f.totalSeats << '\n';

    for (const auto& p : people)
        b << p.passengerID << ' ' << quoted(p.firstName) << ' ' << quoted(p.lastName)
          << ' ' << p.age << ' ' << quoted(p.email) << ' ' << quoted(p.phoneNumber) << '\n';

    c << fixed << setprecision(2);

    for (const auto& r : reservations)
        c << r.reservationID << ' ' << r.passengerID << ' ' << r.flightID << ' '
          << static_cast<int>(r.travelClass) << ' ' << r.totalPrice << ' ' << r.active << '\n';

    a.close();
    b.close();
    c.close();

    return a && b && c;
}
