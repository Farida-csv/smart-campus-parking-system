
#ifndef ILPRCAMERA_H
#define ILPRCAMERA_H

#include <string>
using namespace std;

class ILPRCamera {
public:
    virtual string scanPlate() = 0;

    virtual ~ILPRCamera() {}
};

#endif
