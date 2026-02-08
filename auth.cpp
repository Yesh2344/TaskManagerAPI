#include <iostream>
#include <nlohmann/json.hpp>
#include "config.hpp"
#include "utils.hpp"

class Auth {
public:
    Config config;

    Auth(Config config) : config(config) {}

    bool registerUser(const std::string& username, const std::string& password) {
        // Check if the username is already taken
        if (username == config.username) {
            return false;
        }
        // Hash the password and store it in the database
        std::string hashedPassword = hashPassword(password);
        // Update the configuration file with the new username and password
        std::ofstream file(".env");
        if (file.is_open()) {
            file << "USERNAME=" << username << "\n";
            file << "PASSWORD=" << hashedPassword << "\n";
            file.close();
            return true;
        }
        return false;
    }

    std::string loginUser(const std::string& username, const std::string& password) {
        // Check if the username and password match
        if (username == config.username && password == config.password) {
            return generateToken(username);
        }
        return "";
    }

    bool isValidToken(const std::string& token) {
        // Check if the token is valid
        return token.find("token_") != std::string::npos;
    }
};