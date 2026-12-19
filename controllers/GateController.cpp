#include <iostream>
#include "GateController.h"

using namespace std;

GateController::GateController(ILPRCamera& c, IGate& g, ReservationController& r)
    : camera(c), gate(g), reservations(r) {}

bool GateController::verifyBooking(const string& plate, const string& spotID) const {
    return reservations.hasConfirmedBooking(plate, spotID);
}

bool GateController::enterParking(const string& spotID) {
    string plate = camera.scanPlate();
    cout << "\nScanned Plate: " << plate << endl;

    if (!verifyBooking(plate, spotID)) {
        cout << "Access Denied! No valid booking.\n";
        return false;
    }

    ParkingSpot* spot = reservations.findSpot(spotID);
    if (spot == nullptr || spot->getStatus() != SpotStatus::Reserved) {
        cout << "Access Denied! Spot is not reserved.\n";
        return false;
    }

    reservations.occupySpot(spotID);
    gate.openGate();
    return true;
}

void GateController::closeGate() {
    gate.closeGate();
}
