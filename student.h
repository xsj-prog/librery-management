#ifndef STUDENT_H
#define STUDENT_H

#include "user.h"

class Student : public User {
public:
    Student();
    Student(int studentNumber, const std::string& name);

    std::string getCategory() const override;
    std::string getIdentityNumber() const override;
    std::unique_ptr<User> clone() const override;
};

#endif // STUDENT_H
