#include "ParkingPermit.h"
using namespace std;
ParkingPermit::ParkingPermit(int perID, int ownID, const string& pn, const string& sd, const string& ed, const string& st) : permitID(perID), ownerID(ownID), plateNumber(pn), startDate(sd), endDate(ed), status(st) {}
 int ParkingPermit::getPermitID() const {
 return permitID;}
int ParkingPermit::getOwnerID() const {
return ownerID;}
string ParkingPermit::getPlatenumber() const {
return plateNumber;}
string ParkingPermit::getStartdate() const {
return startDate;}
string ParkingPermit::getEndDate() const {
return endDate;}
string ParkingPermit::getStatus() const {
return status;}

bool ParkingPermit::isValid() const {
return status== "Active";}

void ParkingPermit::revoke() {
status= "Revoked";}

bool ParkingPermit::renew(const string& newEndDate) {
if (status == "Revoked") return false;
endDate=newEndDate;
status= "Active";
return true;}
