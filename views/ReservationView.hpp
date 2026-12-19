#ifndef RESERVATION_VIEW_HPP
#define RESERVATION_VIEW_HPP
#include "ReservationController.hpp"
#include <iostream>
#include <string>
#include <ctime>

using namespace std;

class ReservationView {
private:
    ReservationController& controller;

    static bool readLine(const string& prompt, string& out) {
        cout << prompt;
        return static_cast<bool>(getline(cin, out));
    }

    // Keeps asking until a whole number is entered; returns false only on end of input.
    static bool readInt(const string& prompt, int& out) {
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

public:
    ReservationView(ReservationController& ctrl) : controller(ctrl) {}

    void displayAvailableSpots() const {
        ParkingSpot* available[50];
        int count = controller.getAvailableSpots(available, 50);

        cout << "\nAvailable Parking Spots:\n";
        if (count == 0) {
            cout << "  No available spots right now.\n";
            return;
        }
        for (int i = 0; i < count; i++) {
            cout << "  " << available[i]->toString() << "\n";
        }
    }

    void handleCreateReservation(const string& userId, const string& vehiclePlate) {
        displayAvailableSpots();

        string spotId;
        int hoursFromNow = 0;
        int duration = 0;

        if (!readLine("\nEnter Spot ID to reserve: ", spotId)) return;
        if (!readInt("Start after how many hours from now? ", hoursFromNow)) return;
        if (!readInt("Enter duration in hours: ", duration)) return;

        if (hoursFromNow < 0) {
            cout << "\n[ERROR] Start time cannot be in the past.\n";
            return;
        }

        long long startTime = static_cast<long long>(time(nullptr)) + hoursFromNow * 3600LL;

        try {
            Reservation* res = controller.createReservation(userId, vehiclePlate, spotId, startTime, duration);
            cout << "\n[SUCCESS] Reservation confirmed!\n"
                 << "  ID: " << res->getReservationId() << "\n"
                 << "  Spot: " << res->getSpotId() << "\n"
                 << "  Duration: " << res->getDurationHours() << " hour(s)\n";
        } catch (const exception& e) {
            cout << "\n[ERROR] Could not create reservation: " << e.what() << "\n";
        }
    }

    void handleCancelReservation() {
        string resId;
        if (!readLine("\nEnter Reservation ID to cancel: ", resId)) return;

        long long now = static_cast<long long>(time(nullptr));
        cout << "\n" << controller.cancelReservation(resId, now) << "\n";
    }

    void showMenu(const string& userId, const string& vehiclePlate) {
        while (true) {
            cout << "\n--- Parking & Reservations Menu ---\n"
                 << "1. View Available Parking Spots\n"
                 << "2. Create a Reservation\n"
                 << "3. Cancel a Reservation\n"
                 << "4. Back\n";

            int choice = 0;
            if (!readInt("Choose an option: ", choice)) return;

            if (choice == 1) displayAvailableSpots();
            else if (choice == 2) handleCreateReservation(userId, vehiclePlate);
            else if (choice == 3) handleCancelReservation();
            else if (choice == 4) break;
            else cout << "Invalid choice. Please try again.\n";
        }
    }
};

#endif
