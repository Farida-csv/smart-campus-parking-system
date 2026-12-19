#include "AccountController.h"
#include <algorithm>
#include <iostream>

using namespace std;

namespace {
// Dates are "YYYY-MM-DD" strings, so a plain string comparison orders them correctly.
bool isValidDate(const string& d) {
    if (d.size() != 10) return false;
    for (size_t i = 0; i < d.size(); i++) {
        if (i == 4 || i == 7) { if (d[i] != '-') return false; }
        else if (d[i] < '0' || d[i] > '9') return false;
    }
    int month = stoi(d.substr(5, 2));
    int day = stoi(d.substr(8, 2));
    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
}
}

AccountController::AccountController(IAccountRepository* repo) : nextPermitID(1), repository(repo) {
    if (!repository) return;
    try {
        repository->load(users, vehicles, permits);
    } catch (const exception& e) {
        cerr << "Warning: could not load saved accounts: " << e.what() << "\n";
    }
    for (const auto& permit : permits) {
        nextPermitID = max(nextPermitID, permit.getPermitID() + 1);
    }
}

void AccountController::persist() {
    if (!repository) return;
    try {
        repository->save(users, vehicles, permits);
    } catch (const exception& e) {
        cerr << "Warning: could not save accounts: " << e.what() << "\n";
    }
}

AccountController::~AccountController() {
    for (User* user : users) {
        delete user;
    }
    users.clear();
}

User* AccountController::findUserByID(int userID) {
    for (User* user : users) {
        if (user && user->getUserID() == userID) {
            return user;
        }
    }
    return nullptr;
}

bool AccountController::vehicleExists(const string& plateNumber) const {
    for (const auto& v : vehicles) {
        if (v.getPlateNumber() == plateNumber) {
            return true;
        }
    }
    return false;
}

bool AccountController::vehicleOwnedBy(const string& plateNumber, int ownerID) const {
    for (const auto& v : vehicles) {
        if (v.getPlateNumber() == plateNumber && v.OwnerID() == ownerID) {
            return true;
        }
    }
    return false;
}

bool AccountController::registerStudent(int id, const string& fullname, const string& mail,
                                        int studId, const string& dept, bool isActive) {
    if (findUserByID(id) != nullptr) {
        return false;
    }
    users.push_back(new Student(id, fullname, mail, studId, dept, isActive));
    persist();
    return true;
}

bool AccountController::registerFaculty(int id, const string& fullname, const string& mail,
                                        const string& code, bool isActive) {
    if (findUserByID(id) != nullptr) {
        return false;
    }
    users.push_back(new FacultyMember(id, fullname, mail, code, isActive));
    persist();
    return true;
}

bool AccountController::registerStaff(int id, const string& fullname, const string& mail,
                                      const string& code, bool isActive) {
    if (findUserByID(id) != nullptr) {
        return false;
    }
    users.push_back(new UniversityStaff(id, fullname, mail, code, isActive));
    persist();
    return true;
}

User* AccountController::loginUser(int userID, const string& email) {
    User* user = findUserByID(userID);
    if (!user) {
        return nullptr;
    }
    if (user->login(email)) {
        return user;
    }
    return nullptr;
}

bool AccountController::logoutUser(int userID) {
    User* user = findUserByID(userID);
    if (!user) {
        return false;
    }
    user->logout();
    return true;
}

bool AccountController::addVehicle(const string& plate, const string& model, const string& color, int ownerID) {
    if (plate.empty() || findUserByID(ownerID) == nullptr || vehicleExists(plate)) {
        return false;
    }
    vehicles.emplace_back(plate, color, model, ownerID);
    persist();
    return true;
}

vector<Vehicle> AccountController::getVehiclesByOwner(int ownerID) const {
    vector<Vehicle> result;
    for (const auto& v : vehicles) {
      if (v.OwnerID() == ownerID) {
            result.push_back(v);
        }
    }
    return result;
}

int AccountController::issuePermit(int ownID, const string& pn,
                                   const string& sd, const string& ed) {
    User* owner = findUserByID(ownID);
    if (!owner || !owner->isActive() || !owner->canRequestPermit() || !vehicleOwnedBy(pn, ownID) ||
        !isValidDate(sd) || !isValidDate(ed) || ed < sd) {
        return -1;
    }

    int permitId = nextPermitID++;
    permits.emplace_back(permitId, ownID, pn, sd, ed, "Active");
    persist();
    return permitId;
}

bool AccountController::revokedPermit(int permitID) {
    for (auto& permit : permits) {
        if (permit.getPermitID() == permitID) {
            permit.revoke();
            persist();
            return true;
        }
    }
    return false;
}

bool AccountController::renewPermit(int permitID, const string& newEndDate) {
    for (auto& permit : permits) {
        if (permit.getPermitID() == permitID) {
            if (!isValidDate(newEndDate) || newEndDate < permit.getStartdate()) {
                return false;
            }
            if (!permit.renew(newEndDate)) {
                return false;
            }
            persist();
            return true;
        }
    }
    return false;
}

bool AccountController::isPermitValid(int permitID) const {
    for (const auto& permit : permits) {
        if (permit.getPermitID() == permitID) {
            return permit.isValid();
        }
    }
    return false;
}
