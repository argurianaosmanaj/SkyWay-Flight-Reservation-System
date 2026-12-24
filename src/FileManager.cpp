#include "../include/FileManager.h"
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <set>
#include <sstream>
using namespace std;

template<class Read>
bool readRows(const string& path, Read read) {
    if (!filesystem::exists(path)) return true;
    ifstream input(path);
    if (!input) return false;
    string line;
    while (getline(input, line)) {
        istringstream row(line);
        if ((row >> ws).eof()) continue;
        if (!read(row) || !(row >> ws).eof()) return false;
    }
    return !input.bad();
}

bool loadData(vector<Flight>& flights, vector<Passenger>& people,
              ReservationManager& manager) {
    if (!filesystem::is_directory("data")) return false;
    set<int> ids;
    if (!readRows("data/flights.txt", [&](istream& in) {
        Flight f{};
        if (!(in >> f.flightID >> quoted(f.departure) >> quoted(f.destination)
                 >> quoted(f.date) >> quoted(f.time) >> f.price >> f.totalSeats)
            || f.flightID < 1 || f.flightID > 999999999 || f.price <= 0
            || f.totalSeats < 1 || !ids.insert(f.flightID).second) return false;
        // Rebuild availability from active bookings on every launch.
        f.availableSeats = f.totalSeats;
        flights.push_back(f);
        return true;
    })) return false;
    ids.clear();
    if (!readRows("data/passengers.txt", [&](istream& in) {
        Passenger p{};
        if (!(in >> p.passengerID >> quoted(p.firstName) >> quoted(p.lastName)
                 >> p.age >> quoted(p.email) >> quoted(p.phoneNumber))
            || p.passengerID < 1 || p.passengerID > 999999999
            || !ids.insert(p.passengerID).second) return false;
        people.push_back(p);
        return true;
    })) return false;
    ids.clear();
    return readRows("data/reservations.txt", [&](istream& in) {
        Reservation r{};
        int type;
        if (!(in >> r.reservationID >> r.passengerID >> r.flightID >> type
                 >> r.totalPrice >> r.active) || type < 1 || type > 3
            || r.reservationID < 1 || r.reservationID > 999999999
            || !ids.insert(r.reservationID).second) return false;
        auto* f = findFlight(flights, r.flightID);
        if (!f || !findPassenger(people, r.passengerID)) return false;
        if (r.active && --f->availableSeats < 0) return false;
        r.travelClass = static_cast<TravelClass>(type);
        manager.restore(r);
        return true;
    });
}

bool saveData(const vector<Flight>& flights, const vector<Passenger>& people,
              const vector<Reservation>& reservations) {
    ofstream a("data/flights.tmp"), b("data/passengers.tmp"), c("data/reservations.tmp");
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
    if (!a || !b || !c) return false;
    for (string name : {"flights", "passengers", "reservations"}) {
        error_code error;
        filesystem::rename("data/" + name + ".tmp", "data/" + name + ".txt", error);
        if (error) return false;
    }
    return true;
}
