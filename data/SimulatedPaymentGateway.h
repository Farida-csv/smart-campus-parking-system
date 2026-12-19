
#ifndef SIMULATEDPAYMENTGATEWAY_H
#define SIMULATEDPAYMENTGATEWAY_H

#include "IPaymentGateway.h"

class SimulatedPaymentGateway : public IPaymentGateway {
public:
    bool processPayment(double amount) override;
};

#endif
