# SkyWay — Flight Reservation System

SkyWay is a C++17 console application for managing flights, passengers, and ticket reservations. Group 30 is developing it for **Basic Software Tools (Veglat bazë softuerike)** at the Faculty of Electrical and Computer Engineering (FIEK), University of Prishtina “Hasan Prishtina”.

**Project status — In development.** Options 3, 4 and 5 run a reservation demo. Options 1, 2, 6 and 7 are pending integration.

## Run locally

Install Git and a C++17 compiler such as GCC with `g++`. The commands below use Windows PowerShell. Run them from the folder where you want to keep the project.

```powershell
git clone https://github.com/argurianaosmanaj/SkyWay-Flight-Reservation-System.git
Set-Location SkyWay-Flight-Reservation-System
g++ --version
```

### Reservation demo

From the project root, compile the menu with the reservation module.

```powershell
g++ -std=c++17 -Wall -Wextra main.cpp src/Reservation.cpp -o SkyWay.exe
.\SkyWay.exe
```

The demo uses passenger 1 and flight 101 from Prishtina to Vienna with one seat and an €80 base fare. It keeps bookings in memory until you exit.

1. Choose 3, then 2 for Business. Confirm with 1. The first ticket should show ID 1001 and €120.
2. Choose 5 and enter 1001 to view the ticket. Choosing 3 again should report a full flight.
3. Choose 4, enter 1001 and confirm with 1. You can now book again. The next ID is 1002.
4. Choose 0 to exit. No files in `data/` are changed.

### Test reservations independently

Run these commands from the project root. The test uses in-memory records and checks fares, invalid bookings, cancellation, and ID assignment after restoring records.

```powershell
g++ -std=c++17 -Wall -Wextra tests/test_reservation.cpp src/Reservation.cpp -o TestReservation.exe
.\TestReservation.exe
```

A successful run prints `Reservation tests passed.`

### Full application

Once all modules are integrated, compile the source files together. Start the program from the project root so it can find the `data/` directory.

```powershell
g++ -std=c++17 -Wall -Wextra main.cpp src/Flight.cpp src/Passenger.cpp src/Reservation.cpp src/Reports.cpp src/FileManager.cpp -o SkyWay.exe
.\SkyWay.exe
```

## Planned menu

| Option | Action | Result |
| --- | --- | --- |
| 1 | Manage flights | Add flights, list them, or search by ID or destination. |
| 2 | Manage passengers | Register passengers and search by ID or name. |
| 3 | Book a flight | Check the passenger and available seats, calculate the fare, and confirm the booking. |
| 4 | Cancel a reservation | Mark an active reservation as cancelled and release one seat. |
| 5 | View a ticket | Look up a reservation by ID and display the passenger, route, departure, class, and fare. |
| 6 | Available flights | Show only flights with seats left. |
| 7 | Reports and statistics | Count flights, passengers, and reservations, then display revenue and the most popular destination. |
| 0 | Save and exit | Write the current records to text files and close the application. |

## Example booking and test

Use fictional passenger details for testing. With an empty dataset, add a flight from Prishtina to Vienna with **one seat** and a base fare of **€80**. Register a passenger and note both IDs.

| Travel class | Fare multiplier | Ticket price |
| --- | ---: | ---: |
| Economy | 1× | €80.00 |
| Business | 1.5× | €120.00 |
| First Class | 2× | €160.00 |

After integration, use this sequence to check that the modules work together.

1. Book Business using option 3. Confirm the €120 fare and note the reservation ID.
2. Open the ticket with option 5. Check that the flight disappears from option 6 because the last seat is taken.
3. Check that option 7 reports one active booking and €120 in revenue.
4. Exit with 0, reopen the program, and look up the same reservation.
5. Cancel it with option 4. The flight should have one free seat and revenue should return to €0.
6. Try cancelling again. The program should reject the request and leave the seat count unchanged.

## Project structure and team

Headers in `include/` define the data types and functions shared by the team. Files in `src/` implement the modules. The root file `main.cpp` runs the menu.

| Team member | Responsibility | Files |
| --- | --- | --- |
| Arguriana Osmanaj | Team coordination, menu, input validation, reservations, and tickets | `main.cpp`, `Input.h`, `Reservation.h`, `Reservation.cpp` |
| Gjin Kabashi | Flight registration, search, and seat availability | `Flight.h`, `Flight.cpp` |
| Anisa | Passenger registration, validation, and search | `Passenger.h`, `Passenger.cpp` |
| Elirë Rexhaj | Reports, statistics, and file storage | `Reports.h`, `Reports.cpp`, `FileManager.h`, `FileManager.cpp` |

The storage module uses `data/flights.txt`, `data/passengers.txt`, and `data/reservations.txt`. Keep real passenger details, local test records, and compiled executables out of commits.

## How to contribute

Accept the repository invitation and clone the project once. Use your own branch for development. Replace `FirstName-LastName` with your branch name.

### Start a new branch

```powershell
git switch main
git pull --ff-only origin main
git switch -c FirstName-LastName
git push -u origin FirstName-LastName
```

### Update an existing branch

Save and commit any pending work before switching branches. Bring the latest changes from GitHub into your branch.

```powershell
git switch FirstName-LastName
git fetch origin
git merge origin/main
```

### Commit and request review

Test the change and stage only the files you worked on. This example uses the flight module.

```powershell
git status
git add include/Flight.h src/Flight.cpp
git diff --cached
git commit -m "Add flight search by destination"
git push
```

1. Open a pull request with `main` as the base and your branch as the comparison.
2. Describe what changed, how you tested it, and any dependencies on other modules.
3. Ask a teammate to review the changed files and test the relevant menu options.
4. Discuss feedback in the pull request and push any fixes to the same branch.
5. After approval, merge into `main` and let the team know which changes are ready to pull.
