# Minor edit
#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>

class Config {
public:
    std::string username;
    std::string password;
    std::string database;

    Config() {
        std::ifstream file(".env");
        if (file.is_open()) {
            std::string line;
            while (std::getline(file, line)) {
                if (line.find("USERNAME=") != std::string::npos) {
                    username = line.substr(line.find("=") + 1);
                } else if (line.find("PASSWORD=") != std::string::npos) {
                    password = line.substr(line.find("=") + 1);
                } else if (line.find("DATABASE=") != std::string::npos) {
                    database = line.substr(line.find("=") + 1);
                }
            }
            file.close();
        }
    }
};