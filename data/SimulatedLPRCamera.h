
#ifndef SIMULATEDLPRCAMERA_H
#define SIMULATEDLPRCAMERA_H

#include "ILPRCamera.h"
#include <string>

using namespace std;

class SimulatedLPRCamera : public ILPRCamera {
private:
    string scannedPlate;

public:
    SimulatedLPRCamera(string plate);

    string scanPlate() override;
};

#endif
