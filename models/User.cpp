#include "User.h"
using namespace std;
User::User(int id,const string& fullname, const string& mail, bool isActive) : userID(id) , name(fullname), email(mail), active(isActive), loggedin(false) {}
int User::getUserID() const
{return userID;
}
string User::getName() const {
return name;}
string User::getEmail() const {
return email;}
bool User::isActive() const{
return active;}
bool User::isLoggedin() const {
return loggedin;}
bool User::login(const string& inputEmail) {
if (!active || inputEmail!= email){
return false;}
loggedin= true;
return true;
}

void User::logout() {
loggedin= false;}

bool User::canRequestPermit() const {
return active && loggedin;}

Student::Student(int id, const string& fullname, const string& mail,int studId, const string& dept, bool isActive) : User(id, fullname, mail, isActive),studentID(studId), department(dept) {}
int Student::getstudentID() const {return studentID;}
string Student::getDepartment() const {
return department;}
string Student::getRole() const  {
return "Student: ";}

FacultyMember::FacultyMember(int id, const string& fullname, const string& mail,const string& code, bool isActive) : User(id, fullname, mail, isActive) , facultyCode(code) {}
string FacultyMember:: getFacultyCode() const {
return facultyCode;}
string FacultyMember::getRole() const {
return "Faculty Member: ";}

UniversityStaff::UniversityStaff(int id, const string& fullname, const string& mail,const string& code, bool isActive) : User(id, fullname, mail, isActive) , staffcode(code) {}
string UniversityStaff::getStaffcode() const {
return staffcode;}
string UniversityStaff::getRole() const {
return "University Staff: ";}

