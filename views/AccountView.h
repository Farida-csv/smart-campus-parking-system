#ifndef ACCOUNTVIEW_H
#define ACCOUNTVIEW_H

#include "AccountController.h"
#include "ReservationController.hpp"

class AccountView {
private:
    AccountController& ctrl;
    ReservationController& reservations;
    int currentUserID;

    void registerFlow();
    void loginFlow();
    void showDashboard();
    void showVehicleMenu();
    void showPermitMenu();
    void showParkingMenu();

public:
    AccountView(AccountController& controller, ReservationController& reservationCtrl);
    void start();
};

#endif
