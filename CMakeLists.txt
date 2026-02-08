cmake_minimum_required(VERSION 3.10)
project(TaskManagerAPI)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(nlohmann_json REQUIRED)
find_package(cpp-httplib REQUIRED)
find_package(spdlog REQUIRED)

add_executable(${PROJECT_NAME} main.cpp utils.cpp config.cpp task.cpp auth.cpp logger.cpp)

target_link_libraries(${PROJECT_NAME} nlohmann_json::nlohmann_json cpp-httplib::cpp-httplib spdlog::spdlog)

target_include_directories(${PROJECT_NAME} PUBLIC ${nlohmann_json_INCLUDE_DIRS} ${cpp-httplib_INCLUDE_DIRS} ${spdlog_INCLUDE_DIRS})
# Updated dependencies
