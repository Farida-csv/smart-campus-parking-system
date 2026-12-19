#ifndef CSVACCOUNTREPOSITORY_H
#define CSVACCOUNTREPOSITORY_H

#include <string>
#include "IAccountRepository.h"

// Stores accounts in <directory>/users.csv, vehicles.csv and permits.csv.
class CsvAccountRepository : public IAccountRepository {
private:
    std::string usersPath;
    std::string vehiclesPath;
    std::string permitsPath;

public:
    explicit CsvAccountRepository(const std::string& directory);

    void load(std::vector<User*>& users,
              std::vector<Vehicle>& vehicles,
              std::vector<ParkingPermit>& permits) override;

    void save(const std::vector<User*>& users,
              const std::vector<Vehicle>& vehicles,
              const std::vector<ParkingPermit>& permits) override;
};

#endif
