# Task Manager API

A production-ready task management API with authentication, built with modern C++ best practices.

### Installation

1. Clone the repository: `git clone https://github.com/username/TaskManagerAPI.git`
2. Create a new environment file: `cp .env.example .env`
3. Install dependencies: `cmake .`
4. Build the project: `cmake --build .`
5. Run the API: `./TaskManagerAPI`

### Usage

#### Authentication

* Register a new user: `curl -X POST -H "Content-Type: application/json" -d '{"username": "john", "password": "password"}' http://localhost:8080/register`
* Login: `curl -X POST -H "Content-Type: application/json" -d '{"username": "john", "password": "password"}' http://localhost:8080/login`

#### Tasks

* Create a new task: `curl -X POST -H "Authorization: Bearer <token>" -H "Content-Type: application/json" -d '{"title": "Buy milk", "description": "Buy milk from the store"}' http://localhost:8080/tasks`
* Get all tasks: `curl -X GET -H "Authorization: Bearer <token>" http://localhost:8080/tasks`
* Get a task by ID: `curl -X GET -H "Authorization: Bearer <token>" http://localhost:8080/tasks/<id>`
* Update a task: `curl -X PUT -H "Authorization: Bearer <token>" -H "Content-Type: application/json" -d '{"title": "Buy eggs", "description": "Buy eggs from the store"}' http://localhost:8080/tasks/<id>`
* Delete a task: `curl -X DELETE -H "Authorization: Bearer <token>" http://localhost:8080/tasks/<id>`

### API Documentation

#### Endpoints

* `/register`: Register a new user
* `/login`: Login to the API
* `/tasks`: Create, read, update, and delete tasks
* `/tasks/<id>`: Get, update, and delete a task by ID

#### Request/Response Bodies

* `register`:
	+ Request: `{"username": string, "password": string}`
	+ Response: `{"token": string}`
* `login`:
	+ Request: `{"username": string, "password": string}`
	+ Response: `{"token": string}`
* `tasks`:
	+ Request: `{"title": string, "description": string}`
	+ Response: `[{"id": integer, "title": string, "description": string, "created_at": string}]`
* `tasks/<id>`:
	+ Request: `{"title": string, "description": string}`
	+ Response: `{"id": integer, "title": string, "description": string, "created_at": string}`

### Badges

[![Build Status](https://ci.example.com/TaskManagerAPI/badge.svg)](https://ci.example.com/TaskManagerAPI/)
[![License](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Code Quality](https://img.shields.io/badge/Code%20Quality-A-green.svg)](https://code.example.com/TaskManagerAPI/quality)

Additional details added.
