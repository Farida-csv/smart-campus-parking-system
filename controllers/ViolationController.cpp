#include <algorithm>
#include <iostream>
#include "ViolationController.h"

using namespace std;

ViolationController::ViolationController(ReservationController& r, vector<Violation>& v,
                                         IViolationRepository* repo)
    : reservations(r), violations(v), repository(repo), nextViolationID(1), fineAmount(500.0) {
    for (const auto& violation : violations) {
        nextViolationID = max(nextViolationID, violation.getID() + 1);
    }
}

bool ViolationController::detectUnauthorizedParking(const string& plate, const string& spotID) {
    ParkingSpot* spot = reservations.findSpot(spotID);

    if (spot == nullptr) {
        cout << "Spot not found.\n";
        return false;
    }

    if (spot->getStatus() == SpotStatus::Occupied) {
        cout << "Spot is already occupied.\n";
        return false;
    }

    if (reservations.hasConfirmedBooking(plate, spotID)) {
        cout << "Valid booking. No violation.\n";
        return false;
    }

    reservations.occupySpot(spotID);

    violations.push_back(Violation(nextViolationID, plate, spotID,
                                   "Parking without a valid reservation", fineAmount));
    nextViolationID++;

    if (repository) {
        try {
            repository->saveViolations(violations);
        } catch (const exception& e) {
            cerr << "Warning: could not save violations: " << e.what() << "\n";
        }
    }

    cout << "Unauthorized parking detected!\n";
    cout << "Fine issued successfully.\n";
    return true;
}

void ViolationController::displayViolations() const {
    if (violations.empty()) {
        cout << "No violations found.\n";
        return;
    }
    for (const auto& v : violations) {
        v.displayViolation();
    }
}
