#ifndef STRANGER_H
#define STRANGER_H

#include "user.h"

class Stranger : public User {
public:
    Stranger();
    Stranger(int id, const std::string& name);

    std::string getCategory() const override;
    std::unique_ptr<User> clone() const override;
};

#endif // STRANGER_H
