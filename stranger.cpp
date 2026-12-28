#include "stranger.h"

#include <memory>

Stranger::Stranger() = default;

Stranger::Stranger(int id, const std::string& name) : User(id, name) {}

std::string Stranger::getCategory() const { return "Stranger"; }
std::unique_ptr<User> Stranger::clone() const { return std::make_unique<Stranger>(*this); }
