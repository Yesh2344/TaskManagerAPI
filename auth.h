#ifndef AUTH_H
#define AUTH_H

#include "config.hpp"

class Auth {
public:
    Config config;

    Auth(Config config);
    bool registerUser(const std::string& username, const std::string& password);
    std::string loginUser(const std::string& username, const std::string& password);
    bool isValidToken(const std::string& token);
};

#endif  // AUTH_H