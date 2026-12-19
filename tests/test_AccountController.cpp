#include "AccountController.h"
#include <iostream>

using namespace std;

bool runAccountTests() {
    AccountController ctrl;

    bool regOk = ctrl.registerStudent(1, "Tasneem Ehab", "tasneem@uni.edu", 202601, "CS", true);
    bool dupReg = !ctrl.registerStudent(1, "Tasneem Ehab", "tasneem@uni.edu", 202601, "CS", true);
    bool loginOk = (ctrl.loginUser(1, "tasneem@uni.edu") != nullptr);
    bool badLogin = (ctrl.loginUser(1, "wrong@uni.edu") == nullptr);

    // Model first, then color (same order the view uses).
    bool vehOk = ctrl.addVehicle("CA-999", "Cerato", "Silver", 1);
    bool vehDup = !ctrl.addVehicle("CA-999", "Cerato", "Silver", 1);
    vector<Vehicle> mine = ctrl.getVehiclesByOwner(1);
    bool vehFields = mine.size() == 1 && mine[0].getModel() == "Cerato" && mine[0].getColor() == "Silver";

    int pid = ctrl.issuePermit(1, "CA-999", "2026-10-01", "2027-06-30");
    bool badDates = ctrl.issuePermit(1, "CA-999", "2027-06-30", "2026-10-01") == -1;
    bool validBefore = ctrl.isPermitValid(pid);
    bool renewed = ctrl.renewPermit(pid, "2027-12-31");
    bool revoked = ctrl.revokedPermit(pid);
    bool validAfter = !ctrl.isPermitValid(pid);
    bool noRevive = !ctrl.renewPermit(pid, "2028-12-31") && !ctrl.isPermitValid(pid);

    ctrl.logoutUser(1);

    bool auth = regOk && dupReg && loginOk && badLogin;
    bool veh = vehOk && vehDup && vehFields;
    bool permit = pid > 0 && badDates && validBefore && renewed && revoked && validAfter && noRevive;

    cout << "[AT-01 Auth]    " << (auth ? "PASS" : "FAIL") << "\n";
    cout << "[AT-01 Vehicle] " << (veh ? "PASS" : "FAIL") << "\n";
    cout << "[AT-01 Permit]  " << (permit ? "PASS" : "FAIL") << "\n";
    return auth && veh && permit;
}
