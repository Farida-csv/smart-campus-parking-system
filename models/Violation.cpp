
#include <iostream>
#include "Violation.h"

using namespace std;

Violation::Violation(int id, string plate, string spot,
                     string r, double amount)
    : fine(amount) {

    violationID = id;
    plateNumber = plate;
    spotID = spot;
    reason = r;
}

int Violation::getID() const {
    return violationID;
}

string Violation::getPlateNumber() const {
    return plateNumber;
}

string Violation::getSpotID() const {
    return spotID;
}

string Violation::getReason() const {
    return reason;
}

Fine& Violation::getFine() {
    return fine;
}

const Fine& Violation::getFine() const {
    return fine;
}

void Violation::displayViolation() const {

    cout << "\nViolation ID: " << violationID;
    cout << "\nPlate Number: " << plateNumber;
    cout << "\nSpot ID: " << spotID;
    cout << "\nReason: " << reason;
    cout << "\nFine Amount: " << fine.getAmount();
    cout << "\n";
}
