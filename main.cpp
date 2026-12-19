#include <iostream>
#include <string>

#include "AccountController.h"
#include "AccountView.h"
#include "ReservationController.hpp"
#include "CsvAccountRepository.h"
#include "CsvReservationRepository.h"

using namespace std;

// Defined in the test_*.cpp files and Tests.cpp
bool runAccountTests();
bool testAT02();
bool testAT06();
bool testLateCancel();
bool runGateViolationFineTests();
bool runPersistenceTests();

static bool runAllTests() {
    bool ok = true;

    cout << "\n===== Accounts, vehicles, permits =====\n";
    ok = runAccountTests() && ok;

    cout << "\n===== Reservations =====\n";
    ok = testAT02() && ok;
    ok = testAT06() && ok;
    ok = testLateCancel() && ok;

    cout << "\n===== Gate, violations, fines =====\n";
    ok = runGateViolationFineTests() && ok;

    cout << "\n===== Data persistence =====\n";
    ok = runPersistenceTests() && ok;

    cout << (ok ? "\nAll tests passed.\n" : "\nSome tests FAILED.\n");
    return ok;
}

int main(int argc, char* argv[]) {
    // "parking --test" runs the tests and exits with 0 (pass) or 1 (fail).
    if (argc > 1 && string(argv[1]) == "--test") {
        return runAllTests() ? 0 : 1;
    }

    ParkingSpot spots[] = {
        ParkingSpot("A1", "Zone A - Floor 1"),
        ParkingSpot("A2", "Zone A - Floor 1"),
        ParkingSpot("B1", "Zone B - Ground")
    };

    // Everything the app saves goes to the data/ folder (created on first save).
    const string dataDir = "data";
    CsvAccountRepository accountRepo(dataDir);
    CsvReservationRepository reservationRepo(dataDir);

    ReservationController reservations(spots, 3, &reservationRepo);
    AccountController accounts(&accountRepo);
    AccountView accountView(accounts, reservations);

    while (true) {
        cout << "\n=== Smart Parking System ===\n"
             << "1. Launch application\n"
             << "2. Run acceptance tests\n"
             << "0. Exit\n"
             << "Choose: ";

        string line;
        if (!getline(cin, line) || line == "0") break;

        if (line == "1") accountView.start();
        else if (line == "2") runAllTests();
        else cout << "Invalid choice.\n";
    }
    return 0;
}
