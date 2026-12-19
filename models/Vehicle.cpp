#include "Vehicle.h"

Vehicle::Vehicle(const std::string& plate, const std::string& c, const std::string& m, int id) : plateNumber(plate), color(c), model(m), ownerID(id)  {}
std::string Vehicle::getPlateNumber() const {
return plateNumber;}
std::string Vehicle::getColor() const {
return color;}
std::string Vehicle::getModel() const {
return model;}
int Vehicle::OwnerID() const {
return ownerID;}

void Vehicle::setColor(const std::string& newColor) {color=newColor; }



