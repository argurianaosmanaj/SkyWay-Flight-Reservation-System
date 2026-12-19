#include <iostream>
#include <limits>

using namespace std;

// Display the main menu
void displayMenu() {
    cout << "\n========================================\n";
    cout << "                SKYWAY                  \n";
    cout << "       Flight Reservation System        \n";
    cout << "========================================\n";
    cout << "  1. Manage Flights                     \n";
    cout << "  2. Manage Passengers                  \n";
    cout << "  3. Book a Flight                      \n";
    cout << "  4. Cancel Reservation                 \n";
    cout << "  5. View Ticket                        \n";
    cout << "  6. Available Flights                  \n";
    cout << "  7. Reports and Statistics             \n";
    cout << "  0. Exit                               \n";
    cout << "========================================\n";
    cout << "Enter your choice: ";
}

int main() {
    int choice = -1;

    do {
        displayMenu();

        if (!(cin >> choice)) {
            if (cin.eof()) {
                break;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;

            cout << "Invalid input! Enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                cout << "\nFlight Management\n";
                break;

            case 2:
                cout << "\nPassenger Management\n";
                break;

            case 3:
                cout << "\nBook a Flight\n";
                break;

            case 4:
                cout << "\nCancel Reservation\n";
                break;

            case 5:
                cout << "\nView Ticket\n";
                break;

            case 6:
                cout << "\nAvailable Flights\n";
                break;

            case 7:
                cout << "\nReports and Statistics\n";
                break;

            case 0:
                cout << "\nThank you for choosing SkyWay!\n";
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }

    } while (choice != 0);

    return 0;
}