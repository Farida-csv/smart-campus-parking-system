#ifndef VEHICLE_H
#define VEHICLE_H
#include <string>

class Vehicle
{private:
std::string plateNumber;
std::string color;
std::string model;
int ownerID;
    public:
Vehicle(const std::string& plate, const std::string& c, const std::string& m, int id);
std::string getPlateNumber() const ;
std::string getColor() const;
std::string getModel() const;
int OwnerID() const;
void setColor(const std::string& newColor);


};

#endif // VEHICLE_H
