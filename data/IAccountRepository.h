#ifndef IACCOUNTREPOSITORY_H
#define IACCOUNTREPOSITORY_H

#include <vector>
#include "User.h"
#include "Vehicle.h"
#include "ParkingPermit.h"

// Storage abstraction for accounts. load() appends what it finds to the vectors
// (the caller passes them empty); loaded User objects are owned by the caller.
class IAccountRepository {
public:
    virtual ~IAccountRepository() {}

    virtual void load(std::vector<User*>& users,
                      std::vector<Vehicle>& vehicles,
                      std::vector<ParkingPermit>& permits) = 0;

    virtual void save(const std::vector<User*>& users,
                      const std::vector<Vehicle>& vehicles,
                      const std::vector<ParkingPermit>& permits) = 0;
};

#endif
