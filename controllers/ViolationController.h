#ifndef VIOLATIONCONTROLLER_H
#define VIOLATIONCONTROLLER_H

#include <vector>
#include <string>

#include "Violation.h"
#include "ReservationController.hpp"
#include "IViolationRepository.h"

using namespace std;

class ViolationController {
private:
    ReservationController& reservations;
    vector<Violation>& violations;
    IViolationRepository* repository;   // optional; nullptr = no saving

    int nextViolationID;
    double fineAmount;

public:
    // The violations vector must already hold any previously saved violations
    // (call repository->loadViolations first); new ids continue after the highest one.
    ViolationController(ReservationController& r, vector<Violation>& v,
                        IViolationRepository* repo = nullptr);

    bool detectUnauthorizedParking(const string& plate, const string& spotID);

    void displayViolations() const;
};

#endif
