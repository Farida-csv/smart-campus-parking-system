#ifndef RESERVATION_HPP
#define RESERVATION_HPP
#include <string>
#include <ctime>
#include <stdexcept>
using namespace std;

enum class ReservationStatus {
    Pending,
    Confirmed,
    Cancelled
};

inline string reservationStatusToString(ReservationStatus status) {
    switch (status) {
        case ReservationStatus::Pending:   return "Pending";
        case ReservationStatus::Confirmed: return "Confirmed";
        case ReservationStatus::Cancelled: return "Cancelled";
    }
    return "Unknown";
}

class Reservation {
private:
    string reservationId;
    string userId;
    string vehiclePlate;
    string spotId;
    long long startTime;
    int durationHours;
    ReservationStatus status;

public:
    Reservation(string resId, string uId, string plate, string sId, long long start, int duration,
                ReservationStatus initialStatus = ReservationStatus::Pending): reservationId(resId),
    userId(uId), vehiclePlate(plate), spotId(sId), startTime(start), durationHours(duration), status(initialStatus) {
        if (durationHours <= 0) {
            throw invalid_argument("Duration must be greater than 0 hours.");
        }
    }

    const string& getReservationId() const { return reservationId; }
    const string& getUserId() const { return userId; }
    const string& getVehiclePlate() const { return vehiclePlate; }
    const string& getSpotId() const { return spotId; }
    long long getStartTime() const { return startTime; }
    int getDurationHours() const { return durationHours; }
    ReservationStatus getStatus() const { return status; }

    void confirm() {
        if (status != ReservationStatus::Pending) {
            throw logic_error("Only Pending reservations can be confirmed. Current: " +
                              reservationStatusToString(status));
        }
        status = ReservationStatus::Confirmed;
    }

    bool canCancel(long long currentTime) const {
        if (status == ReservationStatus::Cancelled) {
            return false;
        }
        double secondsDiff = difftime(static_cast<time_t>(startTime), static_cast<time_t>(currentTime));
        return secondsDiff >= 3600.0;
    }

    void cancel(long long currentTime) {
        if (status == ReservationStatus::Cancelled) {
            throw logic_error("Reservation is already cancelled.");
        }
        if (!canCancel(currentTime)) {
            throw logic_error("Cancellation rejected: must cancel at least 1 hour before start time.");
        }
        status = ReservationStatus::Cancelled;
    }
};

#endif
