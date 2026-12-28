#include "student.h"

#include <memory>

Student::Student() = default;

Student::Student(int studentNumber, const std::string& name)
    : User(studentNumber, name) {}

std::string Student::getCategory() const { return "Student"; }
std::string Student::getIdentityNumber() const { return std::to_string(getId()); }
std::unique_ptr<User> Student::clone() const { return std::make_unique<Student>(*this); }
