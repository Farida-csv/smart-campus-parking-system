
#ifndef IPAYMENTGATEWAY_H
#define IPAYMENTGATEWAY_H

class IPaymentGateway {
public:
    virtual bool processPayment(double amount) = 0;

    virtual ~IPaymentGateway() {}
};

#endif
