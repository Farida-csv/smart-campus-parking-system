
#include "Fine.h"

Fine::Fine(double value) {
    amount = value;
    status = Unpaid;
}

double Fine::getAmount() const {
    return amount;
}

FineStatus Fine::getStatus() const {
    return status;
}

void Fine::setStatus(FineStatus s) {
    status = s;
}
