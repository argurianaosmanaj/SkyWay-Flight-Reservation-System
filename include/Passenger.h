#pragma once
#include <string>
#include <vector>

struct Passenger {
    int passengerID;
    std::string firstName, lastName;
    int age;
    std::string email, phoneNumber;
};

const Passenger* findPassenger(const std::vector<Passenger>& people, int id);
void managePassengers(std::vector<Passenger>& people);