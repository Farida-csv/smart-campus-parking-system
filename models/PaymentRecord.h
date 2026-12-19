
#ifndef PAYMENTRECORD_H
#define PAYMENTRECORD_H

class PaymentRecord {
private:
    int paymentID;
    int violationID;
    double amount;
    bool successful;

public:
    PaymentRecord(int pID, int vID,
                  double value, bool result);

    int getPaymentID() const;
    int getViolationID() const;
    double getAmount() const;
    bool isSuccessful() const;

    void displayPayment() const;
};

#endif
