#ifndef GATECONTROLLER_H
#define GATECONTROLLER_H

#include <string>

#include "ILPRCamera.h"
#include "IGate.h"
#include "ReservationController.hpp"

using namespace std;

class GateController {
private:
    ILPRCamera& camera;
    IGate& gate;
    ReservationController& reservations;

public:
    GateController(ILPRCamera& c, IGate& g, ReservationController& r);

    bool verifyBooking(const string& plate, const string& spotID) const;

    bool enterParking(const string& spotID);

    void closeGate();
};

#endif
