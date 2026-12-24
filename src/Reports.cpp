#include "../include/Flight.h"
#include "../include/Passenger.h"
#include "../include/Reports.h"
#include <iostream>
#include <map>
using namespace std;

void displayReports(const vector<Flight>& flights, const vector<Passenger>& people,
                    const vector<Reservation>& reservations) {
    int active = 0, cancelled = 0, best = 0;
    double revenue = 0;
    map<string, int> counts;
    string popular = "None";
    for (const auto& r : reservations) {
        if (!r.active) {
            cancelled++;
            continue;
        }
        active++;
        revenue += r.totalPrice;
        for (const auto& f : flights) {
            if (f.flightID == r.flightID) {
                counts[f.destination]++;
                break;
            }
        }
    }
    for (const auto& item : counts) {
        if (item.second > best) {
            best = item.second;
            popular = item.first;
        }
    }
    cout << "Flights: " << flights.size() << endl
         << "Passengers: " << people.size() << endl
         << "Active: " << active << endl
         << "Cancelled: " << cancelled << endl
         << "Revenue: " << revenue << " EUR" << endl
         << "Top destination: " << popular << endl;
}


