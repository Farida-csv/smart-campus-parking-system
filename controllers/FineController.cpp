#include <algorithm>
#include <iostream>
#include "FineController.h"

using namespace std;

FineController::FineController(vector<Violation>& v,
                               vector<PaymentRecord>& p,
                               IPaymentGateway& gateway,
                               IViolationRepository* repo)
    : violations(v), payments(p), paymentGateway(gateway), repository(repo), nextPaymentID(1) {
    for (const auto& payment : payments) {
        nextPaymentID = max(nextPaymentID, payment.getPaymentID() + 1);
    }
}

void FineController::saveViolations() {
    if (!repository) return;
    try {
        repository->saveViolations(violations);
    } catch (const exception& e) {
        cerr << "Warning: could not save violations: " << e.what() << "\n";
    }
}

void FineController::savePayments() {
    if (!repository) return;
    try {
        repository->savePayments(payments);
    } catch (const exception& e) {
        cerr << "Warning: could not save payments: " << e.what() << "\n";
    }
}

Violation* FineController::findViolation(int violationID) {
    for (auto& v : violations) {
        if (v.getID() == violationID) return &v;
    }
    return nullptr;
}

bool FineController::payFine(int violationID) {
    Violation* violation = findViolation(violationID);
    if (violation == nullptr) {
        cout << "Violation not found.\n";
        return false;
    }

    Fine& fine = violation->getFine();
    if (fine.getStatus() != Unpaid) {
        cout << "Fine cannot be paid.\n";
        return false;
    }

    bool result = paymentGateway.processPayment(fine.getAmount());

    payments.push_back(PaymentRecord(nextPaymentID++, violationID, fine.getAmount(), result));
    savePayments();

    if (result) {
        fine.setStatus(Paid);
        saveViolations();
        cout << "Fine paid successfully!\n";
        return true;
    }

    cout << "Payment failed.\n";
    return false;
}

bool FineController::disputeFine(int violationID) {
    Violation* violation = findViolation(violationID);
    if (violation == nullptr) {
        cout << "Violation not found.\n";
        return false;
    }

    Fine& fine = violation->getFine();
    if (fine.getStatus() != Unpaid) {
        cout << "Cannot dispute this fine.\n";
        return false;
    }

    fine.setStatus(Disputed);
    saveViolations();
    cout << "Fine disputed successfully.\n";
    return true;
}

bool FineController::resolveDispute(int violationID, bool approved) {
    Violation* violation = findViolation(violationID);
    if (violation == nullptr) return false;

    Fine& fine = violation->getFine();
    if (fine.getStatus() != Disputed) return false;

    fine.setStatus(approved ? Waived : Unpaid);
    saveViolations();
    return true;
}

void FineController::displayPayments() const {
    for (const auto& p : payments) {
        p.displayPayment();
    }
}
