# Minor edit
#include <iostream>
#include <spdlog/spdlog.h>

class Logger {
public:
    Config config;

    Logger(Config config) : config(config) {}

    void log(const std::string& message) {
        // Log the message to the console or a file
        spdlog::info(message);
    }
};