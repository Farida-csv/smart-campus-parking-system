#ifndef CSVVIOLATIONREPOSITORY_H
#define CSVVIOLATIONREPOSITORY_H

#include <string>
#include "IViolationRepository.h"

// Stores data in <directory>/violations.csv and payments.csv.
class CsvViolationRepository : public IViolationRepository {
private:
    std::string violationsPath;
    std::string paymentsPath;

public:
    explicit CsvViolationRepository(const std::string& directory);

    void loadViolations(std::vector<Violation>& violations) override;
    void saveViolations(const std::vector<Violation>& violations) override;

    void loadPayments(std::vector<PaymentRecord>& payments) override;
    void savePayments(const std::vector<PaymentRecord>& payments) override;
};

#endif
