ReservationController
 · HPP
#ifndef RESERVATION_CONTROLLER_HPP
#define RESERVATION_CONTROLLER_HPP
#include "ParkingSpot.hpp"
#include "Reservation.hpp"
#include "IReservationRepository.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <stdexcept>
#include <utility>
#include <vector>
using namespace std;
 
const int MAX_RESERVATIONS = 100;
 
class ReservationController {
private:
    ParkingSpot* spots;
    int spotCount;
    Reservation* reservations[MAX_RESERVATIONS];   // fixed array; pointers stay valid
    int reservationCount = 0;
    int nextId = 1;
    IReservationRepository* repository;
 
    static void applyStatus(ParkingSpot& spot, SpotStatus status) {
        spot.release();
        if (status == SpotStatus::Reserved) spot.reserve();
        else if (status == SpotStatus::Occupied) spot.occupy();
    }
 
    void restore() {
        if (!repository) return;
 
        vector<Reservation> saved;
        vector<pair<string, SpotStatus>> statuses;
        try {
            repository->load(saved, statuses);
        } catch (const exception& e) {
            cerr << "Warning: could not load saved reservations: " << e.what() << "\n";
            return;
        }
 
        for (const auto& r : saved) {
            if (reservationCount >= MAX_RESERVATIONS) {
                cerr << "Warning: too many saved reservations; the rest were ignored.\n";
                break;
            }
            reservations[reservationCount++] = new Reservation(r);
            size_t dash = r.getReservationId().rfind('-');   // ids look like "RES-12"
            if (dash != string::npos) {
                try {
                    nextId = max(nextId, stoi(r.getReservationId().substr(dash + 1)) + 1);
                } catch (const exception&) {}
            }
        }
 
        for (const auto& entry : statuses) {
            ParkingSpot* spot = findSpot(entry.first);
            if (spot) applyStatus(*spot, entry.second);
        }
    }
 
    void persist() {
        if (!repository) return;
 
        vector<Reservation> all;
        for (int i = 0; i < reservationCount; i++) {
            all.push_back(*reservations[i]);
        }
        vector<pair<string, SpotStatus>> statuses;
        for (int i = 0; i < spotCount; i++) {
            statuses.push_back({spots[i].getSpotId(), spots[i].getStatus()});
        }
 
        try {
            repository->save(all, statuses);
        } catch (const exception& e) {
            cerr << "Warning: could not save reservations: " << e.what() << "\n";
        }
    }
 
public:
    // If a repository is given, saved reservations and spot statuses are loaded now
    // (they override the statuses the spots were created with) and every change is saved.
    ReservationController(ParkingSpot* spotArray, int count, IReservationRepository* repo = nullptr)
        : spots(spotArray), spotCount(count), repository(repo) {
        restore();
    }
 
    ~ReservationController() {
        for (int i = 0; i < reservationCount; i++) {
            delete reservations[i];
        }
    }
 
    ReservationController(const ReservationController&) = delete;
    ReservationController& operator=(const ReservationController&) = delete;
 
    int getAvailableSpots(ParkingSpot* outAvailable[], int maxSize) const {
        int found = 0;
        for (int i = 0; i < spotCount && found < maxSize; i++) {
            if (spots[i].isAvailable()) {
                outAvailable[found++] = &spots[i];
            }
        }
        return found;
    }
 
    ParkingSpot* findSpot(const string& spotId) {
        for (int i = 0; i < spotCount; i++) {
            if (spots[i].getSpotId() == spotId) {
                return &spots[i];
            }
        }
        return nullptr;
    }
 
    Reservation* findReservation(const string& reservationId) {
        for (int i = 0; i < reservationCount; i++) {
            if (reservations[i]->getReservationId() == reservationId) {
                return reservations[i];
            }
        }
        return nullptr;
    }
 
    Reservation* createReservation(
        const string& userId,
        const string& vehiclePlate,
        const string& spotId,
        long long startTime,
        int durationHours
    ) {
        if (reservationCount >= MAX_RESERVATIONS) {
            throw logic_error("Maximum number of reservations reached.");
        }
 
        ParkingSpot* spot = findSpot(spotId);
        if (!spot) {
            throw invalid_argument("Parking spot '" + spotId + "' not found.");
        }
        if (!spot->isAvailable()) {
            throw logic_error("Parking spot '" + spotId + "' is not available (Status: " +
                              spotStatusToString(spot->getStatus()) + ").");
        }
 
        Reservation reservation("RES-" + to_string(nextId), userId, vehiclePlate, spotId, startTime, durationHours);
        reservation.confirm();
        spot->reserve();
        nextId++;
 
        Reservation* stored = new Reservation(reservation);
        reservations[reservationCount++] = stored;
        persist();
        return stored;
    }
 
    bool hasConfirmedBooking(const string& plate, const string& spotId) const {
        for (int i = 0; i < reservationCount; i++) {
            const Reservation& r = *reservations[i];
            if (r.getVehiclePlate() == plate &&
                r.getSpotId() == spotId &&
                r.getStatus() == ReservationStatus::Confirmed) {
                return true;
            }
        }
        return false;
    }
 
    // Marks a spot as occupied (car entered / parked) and saves it. False if unknown or already occupied.
    bool occupySpot(const string& spotId) {
        ParkingSpot* spot = findSpot(spotId);
        if (!spot || spot->getStatus() == SpotStatus::Occupied) {
            return false;
        }
        spot->occupy();
        persist();
        return true;
    }
 
    string cancelReservation(const string& reservationId, long long currentTime) {
        Reservation* reservation = findReservation(reservationId);
        if (!reservation) {
            return "REJECTED: Reservation '" + reservationId + "' not found.";
        }
 
        try {
            reservation->cancel(currentTime);
            ParkingSpot* spot = findSpot(reservation->getSpotId());
            if (spot) {
                spot->release();
            }
            persist();
            return "SUCCESS: Reservation " + reservationId + " cancelled. Spot " +
                   reservation->getSpotId() + " is now Available.";
        } catch (const logic_error& e) {
            return string("REJECTED: ") + e.what();
        }
    }
};
 
#endif
