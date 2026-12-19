#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

#include "AccountController.h"
#include "ReservationController.hpp"
#include "ViolationController.h"
#include "FineController.h"
#include "SimulatedPaymentGateway.h"
#include "CsvAccountRepository.h"
#include "CsvReservationRepository.h"
#include "CsvViolationRepository.h"

using namespace std;
namespace fs = std::filesystem;

namespace {
// Each test works in its own empty temp folder, so the real data/ folder is never touched.
fs::path freshDir(const string& name) {
    fs::path dir = fs::temp_directory_path() / name;
    fs::remove_all(dir);
    return dir;
}

bool report(const string& name, bool ok) {
    cout << "[" << name << "] " << (ok ? "PASS" : "FAIL") << "\n";
    return ok;
}

bool accountsSurviveRestart() {
    fs::path dir = freshDir("parking_test_accounts");
    int revokedPermit = -1, activePermit = -1;

    {   // first "run" of the program
        CsvAccountRepository repo(dir.string());
        AccountController ctrl(&repo);
        ctrl.registerStudent(1, "Ehab, Tasneem \"Tas\"", "t@uni.edu", 202601, "CS", true);
        ctrl.registerFaculty(2, "Dr. Sara", "sara@uni.edu", "F-77", true);
        ctrl.registerStaff(3, "Omar", "omar@uni.edu", "S-12", false);
        ctrl.addVehicle("CA-999", "Cerato", "Silver", 1);
        ctrl.loginUser(1, "t@uni.edu");
        revokedPermit = ctrl.issuePermit(1, "CA-999", "2026-10-01", "2027-06-30");
        activePermit = ctrl.issuePermit(1, "CA-999", "2026-10-01", "2027-06-30");
        ctrl.revokedPermit(revokedPermit);
    }

    // second "run": everything is loaded back from the files
    CsvAccountRepository repo(dir.string());
    AccountController ctrl(&repo);

    bool sessionNotSaved = ctrl.issuePermit(1, "CA-999", "2026-10-01", "2027-06-30") == -1;

    User* student = ctrl.loginUser(1, "t@uni.edu");
    bool studentOk = student && student->getName() == "Ehab, Tasneem \"Tas\"" &&
                     student->getRole() == "Student: ";
    User* faculty = ctrl.loginUser(2, "sara@uni.edu");
    bool facultyOk = faculty && faculty->getRole() == "Faculty Member: ";
    bool inactiveStaff = ctrl.loginUser(3, "omar@uni.edu") == nullptr;

    vector<Vehicle> cars = ctrl.getVehiclesByOwner(1);
    bool vehicleOk = cars.size() == 1 && cars[0].getPlateNumber() == "CA-999" &&
                     cars[0].getModel() == "Cerato" && cars[0].getColor() == "Silver";

    bool permitsOk = !ctrl.isPermitValid(revokedPermit) && ctrl.isPermitValid(activePermit);
    bool idsContinue = ctrl.issuePermit(1, "CA-999", "2026-10-01", "2027-06-30") == activePermit + 1;

    fs::remove_all(dir);
    return report("Persistence: accounts, vehicles, permits",
                  sessionNotSaved && studentOk && facultyOk && inactiveStaff &&
                  vehicleOk && permitsOk && idsContinue);
}

bool reservationsSurviveRestart() {
    fs::path dir = freshDir("parking_test_reservations");
    long long start = static_cast<long long>(time(nullptr)) + 7200;

    {
        ParkingSpot spots[] = { ParkingSpot("A1", "Zone A"), ParkingSpot("A2", "Zone A"), ParkingSpot("B1", "Zone B") };
        CsvReservationRepository repo(dir.string());
        ReservationController ctrl(spots, 3, &repo);

        ctrl.createReservation("U1", "ABC-123", "A1", start, 2);                      // RES-1, stays confirmed
        Reservation* second = ctrl.createReservation("U2", "XYZ-789", "A2", start, 1); // RES-2, cancelled below
        ctrl.cancelReservation(second->getReservationId(), start - 3600);
        ctrl.occupySpot("B1");
    }

    // new run: spots start out all Available, saved statuses must be applied on top
    ParkingSpot spots[] = { ParkingSpot("A1", "Zone A"), ParkingSpot("A2", "Zone A"), ParkingSpot("B1", "Zone B") };
    CsvReservationRepository repo(dir.string());
    ReservationController ctrl(spots, 3, &repo);

    bool spotsOk = spots[0].getStatus() == SpotStatus::Reserved &&
                   spots[1].getStatus() == SpotStatus::Available &&
                   spots[2].getStatus() == SpotStatus::Occupied;

    Reservation* r1 = ctrl.findReservation("RES-1");
    Reservation* r2 = ctrl.findReservation("RES-2");
    bool reservationsOk = r1 && r1->getStatus() == ReservationStatus::Confirmed &&
                          r1->getDurationHours() == 2 && r1->getStartTime() == start &&
                          r2 && r2->getStatus() == ReservationStatus::Cancelled;

    bool bookingOk = ctrl.hasConfirmedBooking("ABC-123", "A1") &&
                     !ctrl.hasConfirmedBooking("XYZ-789", "A2");

    Reservation* next = ctrl.createReservation("U3", "QQ-1", "A2", start, 1);
    bool idsContinue = next->getReservationId() == "RES-3";

    fs::remove_all(dir);
    return report("Persistence: reservations and spot status",
                  spotsOk && reservationsOk && bookingOk && idsContinue);
}

bool violationsAndPaymentsSurviveRestart() {
    fs::path dir = freshDir("parking_test_violations");
    SimulatedPaymentGateway gateway;

    {
        ParkingSpot spots[] = { ParkingSpot("S1", "A"), ParkingSpot("S2", "A"), ParkingSpot("S3", "B") };
        ReservationController reservations(spots, 3);
        CsvViolationRepository repo(dir.string());
        vector<Violation> violations;
        vector<PaymentRecord> payments;
        repo.loadViolations(violations);
        repo.loadPayments(payments);

        ViolationController violationCtrl(reservations, violations, &repo);
        FineController fineCtrl(violations, payments, gateway, &repo);

        violationCtrl.detectUnauthorizedParking("XYZ999", "S1");
        violationCtrl.detectUnauthorizedParking("QRS111", "S2");
        fineCtrl.payFine(1);
        fineCtrl.disputeFine(2);
    }

    ParkingSpot spots[] = { ParkingSpot("S1", "A"), ParkingSpot("S2", "A"), ParkingSpot("S3", "B") };
    ReservationController reservations(spots, 3);
    CsvViolationRepository repo(dir.string());
    vector<Violation> violations;
    vector<PaymentRecord> payments;
    repo.loadViolations(violations);
    repo.loadPayments(payments);

    bool loaded = violations.size() == 2 && payments.size() == 1 &&
                  violations[0].getPlateNumber() == "XYZ999" &&
                  violations[0].getFine().getAmount() == 500.0 &&
                  violations[0].getFine().getStatus() == Paid &&
                  violations[1].getFine().getStatus() == Disputed &&
                  payments[0].getViolationID() == 1 && payments[0].isSuccessful();

    ViolationController violationCtrl(reservations, violations, &repo);
    FineController fineCtrl(violations, payments, gateway, &repo);
    violationCtrl.detectUnauthorizedParking("NEW123", "S3");
    bool violationIdContinues = violations.size() == 3 && violations.back().getID() == 3;
    fineCtrl.payFine(3);
    bool paymentIdContinues = payments.size() == 2 && payments.back().getPaymentID() == 2;

    fs::remove_all(dir);
    return report("Persistence: violations, fines, payments",
                  loaded && violationIdContinues && paymentIdContinues);
}

bool missingAndCorruptFilesAreHandled() {
    fs::path dir = freshDir("parking_test_corrupt");

    // no files at all: starts empty, no crash
    {
        CsvAccountRepository repo((dir / "does_not_exist").string());
        AccountController ctrl(&repo);
        if (ctrl.loginUser(1, "x@uni.edu") != nullptr) return report("Persistence: missing/corrupt files", false);
    }

    // one bad number, one garbage line and one good row: only the good row is kept
    fs::create_directories(dir);
    {
        ofstream out(dir / "users.csv");
        out << "type,id,name,email,active,field1,field2\n"
            << "Student,abc,Bad Id,b@uni.edu,1,1,CS\n"
            << "this is not a row\n"
            << "Student,5,Good,g@uni.edu,1,12,CS\n";
    }
    CsvAccountRepository repo(dir.string());
    AccountController ctrl(&repo);
    bool onlyGoodRow = ctrl.loginUser(5, "g@uni.edu") != nullptr && ctrl.loginUser(1, "b@uni.edu") == nullptr;

    fs::remove_all(dir);
    return report("Persistence: missing/corrupt files", onlyGoodRow);
}
}  // namespace

bool runPersistenceTests() {
    bool ok = true;
    ok = accountsSurviveRestart() && ok;
    ok = reservationsSurviveRestart() && ok;
    ok = violationsAndPaymentsSurviveRestart() && ok;
    ok = missingAndCorruptFilesAreHandled() && ok;
    return ok;
}
