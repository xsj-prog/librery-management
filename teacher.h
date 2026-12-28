#ifndef TEACHER_H
#define TEACHER_H

#include "user.h"

class Teacher : public User {
public:
    Teacher();
    Teacher(int staffNumber, const std::string& name);

    std::string getCategory() const override;
    std::string getIdentityNumber() const override;
    std::unique_ptr<User> clone() const override;
};

#endif // TEACHER_H
