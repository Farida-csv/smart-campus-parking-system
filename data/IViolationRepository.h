#ifndef IVIOLATIONREPOSITORY_H
#define IVIOLATIONREPOSITORY_H

#include <vector>
#include "Violation.h"
#include "PaymentRecord.h"

// Storage abstraction for violations (each carries its fine) and payment records.
// The load functions append to the vector they are given.
class IViolationRepository {
public:
    virtual ~IViolationRepository() {}

    virtual void loadViolations(std::vector<Violation>& violations) = 0;
    virtual void saveViolations(const std::vector<Violation>& violations) = 0;

    virtual void loadPayments(std::vector<PaymentRecord>& payments) = 0;
    virtual void savePayments(const std::vector<PaymentRecord>& payments) = 0;
};

#endif
