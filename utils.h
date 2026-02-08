#ifndef UTILS_H
#define UTILS_H

#include <string>

std::string generateToken(const std::string& username);
std::string hashPassword(const std::string& password);

#endif  // UTILS_H