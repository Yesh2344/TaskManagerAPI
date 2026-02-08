#ifndef CONFIG_H
#define CONFIG_H

#include <string>

class Config {
public:
    std::string username;
    std::string password;
    std::string database;

    Config();
};

#endif  // CONFIG_H

