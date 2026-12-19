#include "AccountView.h"
#include "ReservationView.hpp"
#include <iostream>
#include <string>

using namespace std;

namespace {
bool readLine(const string& prompt, string& out) {
    cout << prompt;
    return static_cast<bool>(getline(cin, out));
}

// Keeps asking until a whole number is entered; returns false only on end of input.
bool readInt(const string& prompt, int& out) {
    string line;
    while (readLine(prompt, line)) {
        try {
            size_t used = 0;
            int v = stoi(line, &used);
            if (line.find_first_not_of(" \t\r", used) == string::npos) {
                out = v;
                return true;
            }
        } catch (const exception&) {}
        cout << "Please enter a valid number.\n";
    }
    return false;
}
}

AccountView::AccountView(AccountController& controller, ReservationController& reservationCtrl)
    : ctrl(controller), reservations(reservationCtrl), currentUserID(-1) {}

void AccountView::start() {
    while (true) {
        cout << "\n=== Account Menu ===\n";
        cout << "1. Register Student\n";
        cout << "2. Login\n";
        cout << "0. Back\n";

        int choice;
        if (!readInt("Choose: ", choice) || choice == 0) break;

        if (choice == 1) registerFlow();
        else if (choice == 2) loginFlow();
        else cout << "Invalid choice.\n";
    }
}

void AccountView::registerFlow() {
    int id, studId;
    string name, email, dept;

    if (!readInt("User ID: ", id)) return;
    if (!readLine("Full Name: ", name)) return;
    if (!readLine("University Email: ", email)) return;
    if (!readInt("Student ID: ", studId)) return;
    if (!readLine("Department: ", dept)) return;

    if (name.empty() || email.empty()) {
        cout << "Registration failed.\n";
        return;
    }

    bool ok = ctrl.registerStudent(id, name, email, studId, dept, true);
    cout << (ok ? "Registered successfully.\n" : "Registration failed.\n");
}

void AccountView::loginFlow() {
    int id;
    string email;

    if (!readInt("User ID: ", id)) return;
    if (!readLine("Email: ", email)) return;

    if (ctrl.loginUser(id, email) == nullptr) {
        cout << "Invalid credentials.\n";
        return;
    }

    currentUserID = id;
    showDashboard();
    ctrl.logoutUser(currentUserID);
    currentUserID = -1;
}

void AccountView::showDashboard() {
    while (true) {
        cout << "\n--- Dashboard ---\n";
        cout << "1. Manage Vehicles\n";
        cout << "2. Manage Permits\n";
        cout << "3. Parking & Reservations\n";
        cout << "0. Logout\n";

        int choice;
        if (!readInt("Choose: ", choice) || choice == 0) break;

        if (choice == 1) showVehicleMenu();
        else if (choice == 2) showPermitMenu();
        else if (choice == 3) showParkingMenu();
        else cout << "Invalid choice.\n";
    }
}

void AccountView::showVehicleMenu() {
    cout << "\n--- Vehicle Menu ---\n";
    cout << "1. Add Vehicle\n";
    cout << "2. List My Vehicles\n";
    cout << "0. Back\n";

    int choice;
    if (!readInt("Choose: ", choice)) return;

    if (choice == 1) {
        string plate, model, color;
        if (!readLine("Plate: ", plate)) return;
        if (!readLine("Model: ", model)) return;
        if (!readLine("Color: ", color)) return;

        bool ok = ctrl.addVehicle(plate, model, color, currentUserID);
        cout << (ok ? "Vehicle added.\n" : "Failed to add vehicle.\n");
    } else if (choice == 2) {
        vector<Vehicle> mine = ctrl.getVehiclesByOwner(currentUserID);
        cout << "Vehicles count: " << mine.size() << "\n";
        for (const auto& v : mine) {
            cout << "  " << v.getPlateNumber() << " - " << v.getModel() << " (" << v.getColor() << ")\n";
        }
    }
}

void AccountView::showPermitMenu() {
    cout << "\n--- Permit Menu ---\n";
    cout << "1. Issue Permit\n";
    cout << "2. Check Validity\n";
    cout << "3. Renew Permit\n";
    cout << "4. Revoke Permit\n";
    cout << "0. Back\n";

    int choice;
    if (!readInt("Choose: ", choice)) return;

    if (choice == 1) {
        string plate, start, end;
        if (!readLine("Plate: ", plate)) return;
        if (!readLine("Start Date (YYYY-MM-DD): ", start)) return;
        if (!readLine("End Date (YYYY-MM-DD): ", end)) return;

        int pid = ctrl.issuePermit(currentUserID, plate, start, end);
        if (pid > 0) cout << "Issued ID: " << pid << "\n";
        else cout << "Issue failed.\n";
    } else if (choice == 2) {
        int pid;
        if (!readInt("Permit ID: ", pid)) return;
        cout << (ctrl.isPermitValid(pid) ? "VALID\n" : "INVALID\n");
    } else if (choice == 3) {
        int pid;
        string newEnd;
        if (!readInt("Permit ID: ", pid)) return;
        if (!readLine("New End Date (YYYY-MM-DD): ", newEnd)) return;
        cout << (ctrl.renewPermit(pid, newEnd) ? "Renewed.\n" : "Renew failed.\n");
    } else if (choice == 4) {
        int pid;
        if (!readInt("Permit ID: ", pid)) return;
        cout << (ctrl.revokedPermit(pid) ? "Revoked.\n" : "Revoke failed.\n");
    }
}

void AccountView::showParkingMenu() {
    vector<Vehicle> mine = ctrl.getVehiclesByOwner(currentUserID);
    if (mine.empty()) {
        cout << "Add a vehicle first (Manage Vehicles).\n";
        return;
    }

    size_t pick = 0;
    if (mine.size() > 1) {
        cout << "\nWhich vehicle?\n";
        for (size_t i = 0; i < mine.size(); i++) {
            cout << "  " << (i + 1) << ". " << mine[i].getPlateNumber() << "\n";
        }
        int n;
        if (!readInt("Choose: ", n)) return;
        if (n < 1 || n > static_cast<int>(mine.size())) {
            cout << "Invalid choice.\n";
            return;
        }
        pick = static_cast<size_t>(n - 1);
    }

    ReservationView view(reservations);
    view.showMenu(to_string(currentUserID), mine[pick].getPlateNumber());
}
