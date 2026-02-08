#include <gtest/gtest.h>
#include "config.hpp"
#include "auth.hpp"
#include "task.hpp"

TEST(AuthTest, RegisterUser) {
    Config config;
    Auth auth(config);
    bool result = auth.registerUser("john", "password");
    EXPECT_TRUE(result);
}

TEST(AuthTest, LoginUser) {
    Config config;
    Auth auth(config);
    std::string token = auth.loginUser("john", "password");
    EXPECT_FALSE(token.empty());
}

TEST(TaskTest, GetTasks) {
    Config config;
    Task task(config);
    json tasks = task.getTasks();
    EXPECT_FALSE(tasks.empty());
}

TEST(TaskTest, GetTask) {
    Config config;
    Task task(config);
    json taskJson = task.getTask(1);
    EXPECT_FALSE(taskJson.empty());
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}