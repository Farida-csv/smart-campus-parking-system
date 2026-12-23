#ifndef CSVRESERVATIONREPOSITORY_H
#define CSVRESERVATIONREPOSITORY_H

#include <string>
#include <utility>
#include <vector>
#include "IReservationRepository.h"

class CsvReservationRepository : public IReservationRepository {
private:
    std::string reservationsPath;
    std::string spotsPath;

public:
    explicit CsvReservationRepository(const std::string& directory);

    void load(std::vector<Reservation>& reservations,
              std::vector<std::pair<std::string, SpotStatus>>& spotStatuses) override;

    void save(const std::vector<Reservation>& reservations,
              const std::vector<std::pair<std::string, SpotStatus>>& spotStatuses) override;
};

#endif
