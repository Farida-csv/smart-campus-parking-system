#ifndef PARKING_SPOT_HPP
#define PARKING_SPOT_HPP
#include <string>
#include <stdexcept>
using namespace std;

enum class SpotStatus {
    Available,
    Reserved,
    Occupied
};

inline string spotStatusToString(SpotStatus status) {
    switch (status) {
        case SpotStatus::Available: return "Available";
        case SpotStatus::Reserved:  return "Reserved";
        case SpotStatus::Occupied:  return "Occupied";
    }
    return "Unknown";
}

class ParkingSpot {
private:
    string spotId;
    string location;
    SpotStatus status;

public:
    ParkingSpot(string id, string loc, SpotStatus initialStatus = SpotStatus::Available)
        : spotId(move(id)), location(move(loc)), status(initialStatus) {}

    const string& getSpotId() const { return spotId; }
    const string& getLocation() const { return location; }
    SpotStatus getStatus() const { return status; }

    bool isAvailable() const {
        return status == SpotStatus::Available;
    }

    void reserve() {
        if (status != SpotStatus::Available) {
            throw logic_error("Cannot reserve spot " + spotId +
                              ": current status is " + spotStatusToString(status));
        }
        status = SpotStatus::Reserved;
    }

    void occupy() {
        if (status == SpotStatus::Occupied) {
            throw logic_error("Spot " + spotId + " is already occupied.");
        }
        status = SpotStatus::Occupied;
    }

    void release() {
        status = SpotStatus::Available;
    }

    string toString() const {
        return "[" + spotId + "] " + location + " - " + spotStatusToString(status);
    }
};

#endif
