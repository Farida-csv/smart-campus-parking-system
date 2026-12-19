#include "CsvAccountRepository.h"
#include "CsvUtil.h"
#include <algorithm>
#include <filesystem>

using namespace std;

CsvAccountRepository::CsvAccountRepository(const string& directory)
    : usersPath((filesystem::path(directory) / "users.csv").string()),
      vehiclesPath((filesystem::path(directory) / "vehicles.csv").string()),
      permitsPath((filesystem::path(directory) / "permits.csv").string()) {}

void CsvAccountRepository::save(const vector<User*>& users,
                                const vector<Vehicle>& vehicles,
                                const vector<ParkingPermit>& permits) {
    vector<csv::Row> userRows;
    for (const User* u : users) {
        string id = to_string(u->getUserID());
        string active = u->isActive() ? "1" : "0";

        if (const Student* s = dynamic_cast<const Student*>(u)) {
            userRows.push_back({"Student", id, u->getName(), u->getEmail(), active,
                                to_string(s->getstudentID()), s->getDepartment()});
        } else if (const FacultyMember* f = dynamic_cast<const FacultyMember*>(u)) {
            userRows.push_back({"Faculty", id, u->getName(), u->getEmail(), active,
                                f->getFacultyCode(), ""});
        } else if (const UniversityStaff* st = dynamic_cast<const UniversityStaff*>(u)) {
            userRows.push_back({"Staff", id, u->getName(), u->getEmail(), active,
                                st->getStaffcode(), ""});
        }
    }
    csv::writeFile(usersPath, {"type", "id", "name", "email", "active", "field1", "field2"}, userRows);

    vector<csv::Row> vehicleRows;
    for (const auto& v : vehicles) {
        vehicleRows.push_back({v.getPlateNumber(), v.getModel(), v.getColor(), to_string(v.OwnerID())});
    }
    csv::writeFile(vehiclesPath, {"plate", "model", "color", "ownerID"}, vehicleRows);

    vector<csv::Row> permitRows;
    for (const auto& p : permits) {
        permitRows.push_back({to_string(p.getPermitID()), to_string(p.getOwnerID()), p.getPlatenumber(),
                              p.getStartdate(), p.getEndDate(), p.getStatus()});
    }
    csv::writeFile(permitsPath, {"permitID", "ownerID", "plate", "startDate", "endDate", "status"}, permitRows);
}

void CsvAccountRepository::load(vector<User*>& users,
                                vector<Vehicle>& vehicles,
                                vector<ParkingPermit>& permits) {
    for (const auto& r : csv::readFile(usersPath)) {
        try {
            if (r.size() < 7) throw invalid_argument("too few columns");
            int id = stoi(r[1]);
            bool active = (r[4] == "1");

            bool duplicate = any_of(users.begin(), users.end(),
                                    [id](const User* u) { return u->getUserID() == id; });
            if (duplicate) throw invalid_argument("duplicate user id");

            if (r[0] == "Student")      users.push_back(new Student(id, r[2], r[3], stoi(r[5]), r[6], active));
            else if (r[0] == "Faculty") users.push_back(new FacultyMember(id, r[2], r[3], r[5], active));
            else if (r[0] == "Staff")   users.push_back(new UniversityStaff(id, r[2], r[3], r[5], active));
            else throw invalid_argument("unknown user type");
        } catch (const exception&) {
            csv::warnBadRow(usersPath);
        }
    }

    for (const auto& r : csv::readFile(vehiclesPath)) {
        try {
            if (r.size() < 4) throw invalid_argument("too few columns");
            // file order is plate,model,color,ownerID; the Vehicle constructor takes color before model
            vehicles.emplace_back(r[0], r[2], r[1], stoi(r[3]));
        } catch (const exception&) {
            csv::warnBadRow(vehiclesPath);
        }
    }

    for (const auto& r : csv::readFile(permitsPath)) {
        try {
            if (r.size() < 6) throw invalid_argument("too few columns");
            permits.emplace_back(stoi(r[0]), stoi(r[1]), r[2], r[3], r[4], r[5]);
        } catch (const exception&) {
            csv::warnBadRow(permitsPath);
        }
    }
}
