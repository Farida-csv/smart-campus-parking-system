#ifndef ACCOUNTCONTROLLER_H
#define ACCOUNTCONTROLLER_H
#include <string>
#include <vector>
#include "User.h"
#include "Vehicle.h"
#include "ParkingPermit.h"
#include "IAccountRepository.h"

class AccountController
{private:
    std::vector <User*> users;
    std::vector<Vehicle> vehicles;
    std::vector<ParkingPermit> permits;
    int nextPermitID;
    IAccountRepository* repository;   // optional; nullptr = keep everything in memory only
    User* findUserByID(int userID);
    bool vehicleExists(const std::string& plateNumber) const;
    bool vehicleOwnedBy(const std::string& plateNumber, int ownerID) const;
    void persist();
    public:
        // If a repository is given, saved data is loaded now and every change is saved.
        explicit AccountController(IAccountRepository* repo = nullptr);
       ~AccountController();
        AccountController(const AccountController&) = delete;
        AccountController& operator=(const AccountController&) = delete;

bool registerStudent(int id, const std::string& fullname, const std::string& mail,int studId, const std::string& dept, bool isActive= true);
bool registerFaculty(int id, const std::string& fullname, const std::string& mail,const std::string& code, bool isActive= true);
bool registerStaff(int id,  const std::string& fullname, const std::string& mail,const std::string& code, bool isActive= true);

User* loginUser(int userID, const std::string& email);
bool logoutUser(int userID);

bool addVehicle(const std::string& plate, const std::string& model, const std::string& color, int ownerID);
std::vector<Vehicle> getVehiclesByOwner(int ownerID) const;

int issuePermit( int ownID, const std::string& pn, const std::string& sd, const std::string& ed);
bool revokedPermit(int permitID);
bool renewPermit(int permitID, const std::string& newEndDate);
bool isPermitValid(int permitID) const;



};

#endif // ACCOUNTCONTROLLER_H
