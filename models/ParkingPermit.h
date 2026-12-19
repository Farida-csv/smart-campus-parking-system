#ifndef PARKINGPERMIT_H
#define PARKINGPERMIT_H
#include <string>

class ParkingPermit
{private:
int permitID;
int ownerID;
std::string plateNumber;
std::string startDate;
std::string endDate;
std::string status;
public:
ParkingPermit(int perID, int ownID, const std::string& pn, const std::string& sd, const std::string& ed, const std::string& st= "Active");
int getPermitID() const;
int getOwnerID() const;
std::string getPlatenumber() const;
std::string getStartdate() const;
std::string getEndDate() const;
std::string getStatus() const;

bool isValid() const;
void revoke();
bool renew(const std::string& newEndDate);
};

#endif // PARKINGPERMIT_H
