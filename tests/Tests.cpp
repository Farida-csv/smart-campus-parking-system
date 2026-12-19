#include <iostream>
#include <vector>
#include <ctime>

#include "GateController.h"
#include "ViolationController.h"
#include "FineController.h"

#include "SimulatedLPRCamera.h"
#include "SimulatedGate.h"
#include "SimulatedPaymentGateway.h"

using namespace std;

bool runGateViolationFineTests() {
    ParkingSpot spots[] = {
        ParkingSpot("S1", "Building A"),
        ParkingSpot("S2", "Building B")
    };
    ReservationController reservationController(spots, 2);

    long long startTime = static_cast<long long>(time(nullptr)) - 60;
    reservationController.createReservation("U1", "ABC123", "S1", startTime, 2);

    vector<Violation> violations;
    vector<PaymentRecord> payments;

    SimulatedLPRCamera camera("ABC123");
    SimulatedGate gate;
    SimulatedPaymentGateway paymentGateway;

    GateController gateController(camera, gate, reservationController);
    ViolationController violationController(reservationController, violations);
    FineController fineController(violations, payments, paymentGateway);

    // AT-03: License plate verification
    bool at03 = gateController.verifyBooking("ABC123", "S1") &&
                !gateController.verifyBooking("XYZ999", "S1");
    cout << "[AT-03 Plate verification] " << (at03 ? "PASS" : "FAIL") << "\n";

    // AT-04: Gate opening
    bool at04 = gateController.enterParking("S1") &&
                gate.isOpen() &&
                spots[0].getStatus() == SpotStatus::Occupied;
    gateController.closeGate();
    cout << "[AT-04 Gate opening]       " << (at04 ? "PASS" : "FAIL") << "\n";

    // AT-05: Unauthorized parking
    bool at05 = violationController.detectUnauthorizedParking("XYZ999", "S2") &&
                violations.size() == 1 &&
                spots[1].getStatus() == SpotStatus::Occupied;
    cout << "[AT-05 Unauthorized park]  " << (at05 ? "PASS" : "FAIL") << "\n";

    // Fine payment
    bool pay = fineController.payFine(1) &&
               violations[0].getFine().getStatus() == Paid &&
               !fineController.payFine(1);   // paying twice must be refused
    cout << "[Fine payment]             " << (pay ? "PASS" : "FAIL") << "\n";

    cout << "\n--- Violations ---";
    violationController.displayViolations();
    cout << "\n--- Payments ---";
    fineController.displayPayments();

    return at03 && at04 && at05 && pay;
}
