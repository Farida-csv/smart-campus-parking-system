
#ifndef SIMULATEDGATE_H
#define SIMULATEDGATE_H

#include "IGate.h"

class SimulatedGate : public IGate {
private:
    bool open;

public:
    SimulatedGate();

    void openGate() override;
    void closeGate() override;
    bool isOpen() const override;
};

#endif
