
#ifndef FINE_H
#define FINE_H

enum FineStatus {
    Unpaid,
    Paid,
    Disputed,
    Waived
};

class Fine {
private:
    double amount;
    FineStatus status;

public:
    Fine(double value);

    double getAmount() const;
    FineStatus getStatus() const;

    void setStatus(FineStatus s);
};

#endif
