#include "CsvViolationRepository.h"
#include "CsvUtil.h"
#include <filesystem>
#include <iomanip>
#include <sstream>

using namespace std;

namespace {
string fineStatusToString(FineStatus s) {
    switch (s) {
        case Unpaid:   return "Unpaid";
        case Paid:     return "Paid";
        case Disputed: return "Disputed";
        case Waived:   return "Waived";
    }
    return "Unpaid";
}

FineStatus fineStatusFromString(const string& s) {
    if (s == "Unpaid")   return Unpaid;
    if (s == "Paid")     return Paid;
    if (s == "Disputed") return Disputed;
    if (s == "Waived")   return Waived;
    throw invalid_argument("unknown fine status");
}

string money(double value) {
    ostringstream out;
    out << fixed << setprecision(2) << value;
    return out.str();
}
}

CsvViolationRepository::CsvViolationRepository(const string& directory)
    : violationsPath((filesystem::path(directory) / "violations.csv").string()),
      paymentsPath((filesystem::path(directory) / "payments.csv").string()) {}

void CsvViolationRepository::saveViolations(const vector<Violation>& violations) {
    vector<csv::Row> rows;
    for (const auto& v : violations) {
        rows.push_back({to_string(v.getID()), v.getPlateNumber(), v.getSpotID(), v.getReason(),
                        money(v.getFine().getAmount()), fineStatusToString(v.getFine().getStatus())});
    }
    csv::writeFile(violationsPath, {"violationID", "plate", "spotID", "reason", "fineAmount", "fineStatus"}, rows);
}

void CsvViolationRepository::loadViolations(vector<Violation>& violations) {
    for (const auto& r : csv::readFile(violationsPath)) {
        try {
            if (r.size() < 6) throw invalid_argument("too few columns");
            FineStatus status = fineStatusFromString(r[5]);
            violations.emplace_back(stoi(r[0]), r[1], r[2], r[3], stod(r[4]));
            violations.back().getFine().setStatus(status);
        } catch (const exception&) {
            csv::warnBadRow(violationsPath);
        }
    }
}

void CsvViolationRepository::savePayments(const vector<PaymentRecord>& payments) {
    vector<csv::Row> rows;
    for (const auto& p : payments) {
        rows.push_back({to_string(p.getPaymentID()), to_string(p.getViolationID()),
                        money(p.getAmount()), p.isSuccessful() ? "1" : "0"});
    }
    csv::writeFile(paymentsPath, {"paymentID", "violationID", "amount", "successful"}, rows);
}

void CsvViolationRepository::loadPayments(vector<PaymentRecord>& payments) {
    for (const auto& r : csv::readFile(paymentsPath)) {
        try {
            if (r.size() < 4) throw invalid_argument("too few columns");
            payments.emplace_back(stoi(r[0]), stoi(r[1]), stod(r[2]), r[3] == "1");
        } catch (const exception&) {
            csv::warnBadRow(paymentsPath);
        }
    }
}
