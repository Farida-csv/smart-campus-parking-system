
#include <iostream>
#include "PaymentRecord.h"

using namespace std;

PaymentRecord::PaymentRecord(int pID, int vID,
                             double value, bool result) {

    paymentID = pID;
    violationID = vID;
    amount = value;
    successful = result;
}

int PaymentRecord::getPaymentID() const { return paymentID; }
int PaymentRecord::getViolationID() const { return violationID; }
double PaymentRecord::getAmount() const { return amount; }
bool PaymentRecord::isSuccessful() const { return successful; }

void PaymentRecord::displayPayment() const {

    cout << "\nPayment ID: " << paymentID;
    cout << "\nViolation ID: " << violationID;
    cout << "\nAmount: " << amount;

    if (successful)
        cout << "\nPayment Successful\n";
    else
        cout << "\nPayment Failed\n";
}
