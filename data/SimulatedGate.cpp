
#include <iostream>
#include "SimulatedGate.h"

using namespace std;

SimulatedGate::SimulatedGate() {
    open = false;
}

void SimulatedGate::openGate() {
    open = true;
    cout << "Gate Opened Successfully!\n";
}

void SimulatedGate::closeGate() {
    open = false;
    cout << "Gate Closed!\n";
}

bool SimulatedGate::isOpen() const {
    return open;
}
