#ifndef IRESERVATIONREPOSITORY_H
#define IRESERVATIONREPOSITORY_H

#include <string>
#include <utility>
#include <vector>
#include "Reservation.hpp"
#include "ParkingSpot.hpp"

// Storage abstraction for reservations and the status of each parking spot (by spot id).
// load() appends to / fills the containers it is given.
class IReservationRepository {
public:
    virtual ~IReservationRepository() {}

    virtual void load(std::vector<Reservation>& reservations,
                      std::vector<std::pair<std::string, SpotStatus>>& spotStatuses) = 0;

    virtual void save(const std::vector<Reservation>& reservations,
                      const std::vector<std::pair<std::string, SpotStatus>>& spotStatuses) = 0;
};

#endif
