#pragma once

#include <stdexcept>
#include <string>
#include <utility>

class StoragePlace {
public:
    StoragePlace(int id, std::string name) : id_(id), name_(std::move(name)) {
        if (name_.find_first_not_of(" \t\r\n") == std::string::npos) {
            throw std::invalid_argument("Введите название места хранения.");
        }
    }

    int id() const { return id_; }
    const std::string& name() const { return name_; }

private:
    int id_;
    std::string name_;
};
