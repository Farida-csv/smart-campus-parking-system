#ifndef USER_H
#define USER_H
#include <string>

class User
{
private:
int userID;
std::string name;
std::string email;
bool active;
bool loggedin;

public:
User(int id,const std::string& fullname, const std::string& mail, bool isActive= true);
virtual ~User()= default;

int getUserID() const;
std::string getName() const;
std::string getEmail() const;
bool isActive() const;
bool isLoggedin() const;

bool login(const std::string& inputEmail);
void logout();

virtual std::string getRole() const=0;
virtual bool canRequestPermit() const;

};


class Student : public User {
private:
int studentID;
std::string department;
public:
Student(int id, const std::string& fullname, const std::string& mail,int studId, const std::string& dept, bool isActive= true);
int getstudentID() const;
std::string getDepartment() const;
std::string getRole() const override;
};

class FacultyMember  : public User {
private:
std::string facultyCode;
public:
FacultyMember(int id, const std::string& fullname, const std::string& mail,const std::string& code, bool isActive= true);
std::string getFacultyCode() const;
std::string getRole() const override;
    };

class UniversityStaff : public User {
private:
std::string staffcode;
public:
UniversityStaff(int id, const std::string& fullname, const std::string& mail,const std::string& code, bool isActive= true);
std::string getStaffcode() const;
std::string getRole() const override;
};
#endif // USER_H
