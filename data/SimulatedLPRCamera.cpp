
#include "SimulatedLPRCamera.h"

SimulatedLPRCamera::SimulatedLPRCamera(string plate) {
    scannedPlate = plate;
}

string SimulatedLPRCamera::scanPlate() {
    return scannedPlate;
}
