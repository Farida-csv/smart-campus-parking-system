#ifndef CSVRESERVATIONREPOSITORY_H
#define CSVRESERVATIONREPOSITORY_H

#include <string>
#include "IReservationRepository.h"

// Stores data in <directory>/reservations.csv and spots.csv.
class CsvReservationRepository : public IReservationRepository {
private:
    std::string reservationsPath;
    std::string spotsPath;

public:
    explicit CsvReservationRepository(const std::string& directory);

    void load(std::vector<Reservation>& reservations,
              std::map<std::string, SpotStatus>& spotStatuses) override;

    void save(const std::vector<Reservation>& reservations,
              const std::map<std::string, SpotStatus>& spotStatuses) override;
};

#endif
