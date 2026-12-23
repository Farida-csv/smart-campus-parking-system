#include "CsvReservationRepository.h"
#include "CsvUtil.h"
#include <filesystem>

using namespace std;

namespace {
ReservationStatus reservationStatusFromString(const string& s) {
    if (s == "Pending")   return ReservationStatus::Pending;
    if (s == "Confirmed") return ReservationStatus::Confirmed;
    if (s == "Cancelled") return ReservationStatus::Cancelled;
    throw invalid_argument("unknown reservation status");
}

SpotStatus spotStatusFromString(const string& s) {
    if (s == "Available") return SpotStatus::Available;
    if (s == "Reserved")  return SpotStatus::Reserved;
    if (s == "Occupied")  return SpotStatus::Occupied;
    throw invalid_argument("unknown spot status");
}
}

CsvReservationRepository::CsvReservationRepository(const string& directory)
    : reservationsPath((filesystem::path(directory) / "reservations.csv").string()),
      spotsPath((filesystem::path(directory) / "spots.csv").string()) {}

void CsvReservationRepository::save(const vector<Reservation>& reservations,
                                    const vector<pair<string, SpotStatus>>& spotStatuses) {
    vector<csv::Row> reservationRows;
    for (const auto& r : reservations) {
        reservationRows.push_back({r.getReservationId(), r.getUserId(), r.getVehiclePlate(), r.getSpotId(),
                                   to_string(r.getStartTime()), to_string(r.getDurationHours()),
                                   reservationStatusToString(r.getStatus())});
    }
    csv::writeFile(reservationsPath,
                   {"reservationID", "userID", "plate", "spotID", "startTime", "durationHours", "status"},
                   reservationRows);

    vector<csv::Row> spotRows;
    for (const auto& entry : spotStatuses) {
        spotRows.push_back({entry.first, spotStatusToString(entry.second)});
    }
    csv::writeFile(spotsPath, {"spotID", "status"}, spotRows);
}

void CsvReservationRepository::load(vector<Reservation>& reservations,
                                    vector<pair<string, SpotStatus>>& spotStatuses) {
    for (const auto& r : csv::readFile(reservationsPath)) {
        try {
            if (r.size() < 7) throw invalid_argument("too few columns");
            reservations.emplace_back(r[0], r[1], r[2], r[3], stoll(r[4]), stoi(r[5]),
                                      reservationStatusFromString(r[6]));
        } catch (const exception&) {
            csv::warnBadRow(reservationsPath);
        }
    }

    for (const auto& r : csv::readFile(spotsPath)) {
        try {
            if (r.size() < 2) throw invalid_argument("too few columns");
            spotStatuses.push_back({r[0], spotStatusFromString(r[1])});
        } catch (const exception&) {
            csv::warnBadRow(spotsPath);
        }
    }
}
