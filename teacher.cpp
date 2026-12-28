#include "teacher.h"

#include <memory>

Teacher::Teacher() = default;

Teacher::Teacher(int staffNumber, const std::string& name)
    : User(staffNumber, name) {}

std::string Teacher::getCategory() const { return "Teacher"; }
std::string Teacher::getIdentityNumber() const { return std::to_string(getId()); }
std::unique_ptr<User> Teacher::clone() const { return std::make_unique<Teacher>(*this); }
