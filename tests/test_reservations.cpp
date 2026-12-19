#include "ReservationController.hpp"
#include <iostream>
#include <ctime>

using namespace std;

bool testAT02() {
    ParkingSpot spots[] = {
        ParkingSpot("A1", "Zone A - Floor 1"),
        ParkingSpot("A2", "Zone A - Floor 1"),
        ParkingSpot("B1", "Zone B - Ground", SpotStatus::Occupied)
    };
    ReservationController controller(spots, 3);

    ParkingSpot* available[10];
    int availCount = controller.getAvailableSpots(available, 10);

    long long start = static_cast<long long>(time(nullptr)) + 7200;
    Reservation* res = controller.createReservation("U101", "ABC-123", "A1", start, 2);

    bool ok = availCount == 2 &&
              res->getStatus() == ReservationStatus::Confirmed &&
              res->getDurationHours() == 2 &&
              controller.findSpot("A1")->getStatus() == SpotStatus::Reserved &&
              controller.getAvailableSpots(available, 10) == 1;

    cout << (ok ? "[PASS] AT-02: Available spots & booking\n" : "[FAIL] AT-02\n");
    return ok;
}

bool testAT06() {
    ParkingSpot spots[] = { ParkingSpot("A1", "Zone A - Floor 1") };
    ReservationController controller(spots, 1);

    long long start = static_cast<long long>(time(nullptr)) + 7200;
    Reservation* res = controller.createReservation("U101", "ABC-123", "A1", start, 2);

    string msg = controller.cancelReservation(res->getReservationId(), start - 3600);

    bool ok = msg.find("SUCCESS") == 0 &&
              res->getStatus() == ReservationStatus::Cancelled &&
              controller.findSpot("A1")->getStatus() == SpotStatus::Available;

    cout << (ok ? "[PASS] AT-06: Valid cancellation (>= 1 hour ahead)\n" : "[FAIL] AT-06\n");
    return ok;
}

bool testLateCancel() {
    ParkingSpot spots[] = { ParkingSpot("A1", "Zone A - Floor 1") };
    ReservationController controller(spots, 1);

    long long start = static_cast<long long>(time(nullptr)) + 7200;
    Reservation* res = controller.createReservation("U101", "ABC-123", "A1", start, 2);

    string msg = controller.cancelReservation(res->getReservationId(), start - 1800);

    bool ok = msg.find("REJECTED") == 0 &&
              res->getStatus() == ReservationStatus::Confirmed &&
              controller.findSpot("A1")->getStatus() == SpotStatus::Reserved;

    cout << (ok ? "[PASS] Late cancellation rejected (< 1 hour)\n" : "[FAIL] Late cancellation\n");
    return ok;
}
