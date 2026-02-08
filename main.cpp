#include <iostream>
#include <nlohmann/json.hpp>
#include <httplib.h>
#include "config.hpp"
#include "auth.hpp"
#include "task.hpp"
#include "logger.hpp"

using json = nlohmann::json;

int main() {
    Config config;
    Auth auth(config);
    Task task(config);
    Logger logger(config);

    httplib::Server svr;

    svr.Get("/register", [&](const httplib::Request& req, httplib::Response& res) {
        json body = json::parse(req.body);
        if (auth.registerUser(body["username"], body["password"])) {
            res.status = 201;
            res.set_content("User registered successfully", "text/plain");
        } else {
            res.status = 400;
            res.set_content("Username or password is invalid", "text/plain");
        }
    });

    svr.Get("/login", [&](const httplib::Request& req, httplib::Response& res) {
        json body = json::parse(req.body);
        std::string token = auth.loginUser(body["username"], body["password"]);
        if (!token.empty()) {
            res.status = 200;
            res.set_content(token, "text/plain");
        } else {
            res.status = 401;
            res.set_content("Invalid username or password", "text/plain");
        }
    });

    svr.Get("/tasks", [&](const httplib::Request& req, httplib::Response& res) {
        std::string token = req.get_header_value("Authorization");
        if (auth.isValidToken(token)) {
            json tasks = task.getTasks();
            res.status = 200;
            res.set_content(tasks.dump(), "application/json");
        } else {
            res.status = 401;
            res.set_content("Invalid token", "text/plain");
        }
    });

    svr.Get("/tasks/:id", [&](const httplib::Request& req, httplib::Response& res) {
        std::string token = req.get_header_value("Authorization");
        if (auth.isValidToken(token)) {
            int id = std::stoi(req.params.get("id"));
            json task = task.getTask(id);
            if (!task.empty()) {
                res.status = 200;
                res.set_content(task.dump(), "application/json");
            } else {
                res.status = 404;
                res.set_content("Task not found", "text/plain");
            }
        } else {
            res.status = 401;
            res.set_content("Invalid token", "text/plain");
        }
    });

    svr.Post("/tasks", [&](const httplib::Request& req, httplib::Response& res) {
        std::string token = req.get_header_value("Authorization");
        if (auth.isValidToken(token)) {
            json body = json::parse(req.body);
            int id = task.createTask(body["title"], body["description"]);
            if (id > 0) {
                res.status = 201;
                res.set_content("Task created successfully", "text/plain");
            } else {
                res.status = 400;
                res.set_content("Failed to create task", "text/plain");
            }
        } else {
            res.status = 401;
            res.set_content("Invalid token", "text/plain");
        }
    });

    svr.Put("/tasks/:id", [&](const httplib::Request& req, httplib::Response& res) {
        std::string token = req.get_header_value("Authorization");
        if (auth.isValidToken(token)) {
            int id = std::stoi(req.params.get("id"));
            json body = json::parse(req.body);
            if (task.updateTask(id, body["title"], body["description"])) {
                res.status = 200;
                res.set_content("Task updated successfully", "text/plain");
            } else {
                res.status = 400;
                res.set_content("Failed to update task", "text/plain");
            }
        } else {
            res.status = 401;
            res.set_content("Invalid token", "text/plain");
        }
    });

    svr.Delete("/tasks/:id", [&](const httplib::Request& req, httplib::Response& res) {
        std::string token = req.get_header_value("Authorization");
        if (auth.isValidToken(token)) {
            int id = std::stoi(req.params.get("id"));
            if (task.deleteTask(id)) {
                res.status = 200;
                res.set_content("Task deleted successfully", "text/plain");
            } else {
                res.status = 400;
                res.set_content("Failed to delete task", "text/plain");
            }
        } else {
            res.status = 401;
            res.set_content("Invalid token", "text/plain");
        }
    });

    svr.listen("localhost", 8080);
    return 0;
}