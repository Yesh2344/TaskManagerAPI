#ifndef LOGGER_H
#define LOGGER_H

#include "config.hpp"

class Logger {
public:
    Config config;

    Logger(Config config);
    void log(const std::string& message);
};

#endif  // LOGGER_H