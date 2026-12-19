
#include <iostream>
#include "SimulatedPaymentGateway.h"

using namespace std;

bool SimulatedPaymentGateway::processPayment(double amount) {

    if (amount > 0) {
        cout << "Processing payment...\n";
        return true;
    }

    return false;
}
