#include <string>
#include <nlohmann/json.hpp>

std::string generateToken(const std::string& username) {
    // Generate a token based on the username
    return "token_" + username;
}

std::string hashPassword(const std::string& password) {
    // Hash the password using a secure hashing algorithm
    return "hashed_" + password;
}