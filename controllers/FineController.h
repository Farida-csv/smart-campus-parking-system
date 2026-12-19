#ifndef FINECONTROLLER_H
#define FINECONTROLLER_H

#include <vector>

#include "Violation.h"
#include "PaymentRecord.h"
#include "IPaymentGateway.h"
#include "IViolationRepository.h"

using namespace std;

class FineController {
private:
    vector<Violation>& violations;
    vector<PaymentRecord>& payments;
    IPaymentGateway& paymentGateway;
    IViolationRepository* repository;   // optional; nullptr = no saving
    int nextPaymentID;

    Violation* findViolation(int violationID);
    void saveViolations();
    void savePayments();

public:
    FineController(vector<Violation>& v,
                   vector<PaymentRecord>& p,
                   IPaymentGateway& gateway,
                   IViolationRepository* repo = nullptr);

    bool payFine(int violationID);
    bool disputeFine(int violationID);
    bool resolveDispute(int violationID, bool approved);

    void displayPayments() const;
};

#endif
