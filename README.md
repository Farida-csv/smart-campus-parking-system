# University Smart Parking Management System

A C++17 console application built with an MVC architecture and CSV-based persistence.

## Project Structure
- `models/` — Domain entities (`User`, `Vehicle`, `ParkingPermit`, `ParkingSpot`, `Reservation`, `Violation`, `Fine`, `PaymentRecord`)
- `controllers/` — Business logic (`AccountController`, `ReservationController`, `GateController`, `ViolationController`, `FineController`)
- `views/` — Console UI (`AccountView`, `ReservationView`)
- `data/` — Interfaces, simulated hardware, and CSV repositories (`CsvUtil.h`, `Csv*Repository`)
- `tests/` — Automated unit and persistence tests
- `main.cpp` — Application entry point

## How to Build & Run

### Using `g++` (Windows PowerShell)
```powershell
g++ -std=c++17 -I. -Imodels -Icontrollers -Iviews -Idata -Itests main.cpp models/*.cpp controllers/*.cpp views/*.cpp data/*.cpp tests/*.cpp -o parking.exe