#include "../include/FileManager.h"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <set>
#include <filesystem>
using namespace std;

bool saveData(const vector<Flight> &flights, const vector<Passenger> &people,
              const vector<Reservation> &reservations)
{
    ofstream a("data/flights.txt"), b("data/passengers.txt"), c("data/reservations.txt");

    if (!a || !b || !c)
        return false;

    a << setprecision(17);

    for (const auto &f : flights)
        a << f.flightID << ' ' << quoted(f.departure) << ' ' << quoted(f.destination)
          << ' ' << quoted(f.date) << ' ' << quoted(f.time) << ' ' << f.price
          << ' ' << f.totalSeats << '\n';

    for (const auto &p : people)
        b << p.passengerID << ' ' << quoted(p.firstName) << ' ' << quoted(p.lastName)
          << ' ' << p.age << ' ' << quoted(p.email) << ' ' << quoted(p.phoneNumber) << '\n';

    c << fixed << setprecision(2);

    for (const auto &r : reservations)
        c << r.reservationID << ' ' << r.passengerID << ' ' << r.flightID << ' '
          << static_cast<int>(r.travelClass) << ' ' << r.totalPrice << ' ' << r.active << '\n';

    a.close();
    b.close();
    c.close();

    return a && b && c;
}
bool loadData(vector<Flight> &flights, vector<Passenger> &people, ReservationManager &manager)
{
    ifstream a("data/flights.txt"), b("data/passengers.txt"), c("data/reservations.txt");

    if ((!a && filesystem::exists("data/flights.txt")) ||
        (!b && filesystem::exists("data/passengers.txt")) ||
        (!c && filesystem::exists("data/reservations.txt")))
        return false;

    string line;
    char extra;

    while (getline(a, line))
    {
        if (line.empty())
            continue;
        istringstream in(line);
        Flight f{};

        if (!(in >> f.flightID >> quoted(f.departure) >> quoted(f.destination) >> quoted(f.date) >> quoted(f.time) >> f.price >> f.totalSeats) || in >> extra || f.flightID < 1 || f.flightID > 999999999 ||
            f.price <= 0 || f.totalSeats < 1 || findFlight(flights, f.flightID))
            return false;

        f.availableSeats = f.totalSeats;
        flights.push_back(f);
    }

    while (getline(b, line))
    {
        if (line.empty())
            continue;
        istringstream in(line);
        Passenger p{};

        if (!(in >> p.passengerID >> quoted(p.firstName) >> quoted(p.lastName) >> p.age >> quoted(p.email) >> quoted(p.phoneNumber)) || in >> extra ||
            p.passengerID < 1 || p.passengerID > 999999999 || p.age < 1 ||
            p.age > 120 || findPassenger(people, p.passengerID))
            return false;

        people.push_back(p);
    }

    set<int> ids;

    while (getline(c, line))
    {
        if (line.empty())
            continue;
        istringstream in(line);
        Reservation r{};
        int type;

        if (!(in >> r.reservationID >> r.passengerID >> r.flightID >> type >> r.totalPrice >> r.active) || in >> extra || type < 1 || type > 3 ||
            r.totalPrice <= 0 || r.reservationID < 1 || r.reservationID > 999999999 ||
            !ids.insert(r.reservationID).second)
            return false;

        Flight *f = findFlight(flights, r.flightID);

        if (!f || !findPassenger(people, r.passengerID))
            return false;
        if (r.active && --f->availableSeats < 0)
            return false;

        r.travelClass = static_cast<TravelClass>(type);
        manager.restore(r);
    }

    return !a.bad() && !b.bad() && !c.bad();
}