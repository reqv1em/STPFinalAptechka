#pragma once

#include <string>
#include <utility>

class Category {
public:
    Category(int id, std::string name) : id_(id), name_(std::move(name)) {}

    int id() const { return id_; }
    const std::string& name() const { return name_; }

private:
    int id_;
    std::string name_;
};
