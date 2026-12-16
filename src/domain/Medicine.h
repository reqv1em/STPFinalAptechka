#pragma once

#include <stdexcept>
#include <string>
#include <utility>

class Medicine {
public:
    Medicine(int id, std::string name, int quantity, int placeId) : id_(id) {
        edit(std::move(name), quantity, placeId);
    }

    int id() const { return id_; }
    const std::string& name() const { return name_; }
    int quantity() const { return quantity_; }
    int placeId() const { return placeId_; }

    void edit(std::string name, int quantity, int placeId) {
        if (name.find_first_not_of(" \t\r\n") == std::string::npos) {
            throw std::invalid_argument("Введите название лекарства.");
        }
        if (quantity < 0 || placeId < 1) {
            throw std::invalid_argument("Количество должно быть неотрицательным, а ID места — положительным.");
        }
        name_ = std::move(name);
        quantity_ = quantity;
        placeId_ = placeId;
    }

private:
    int id_;
    std::string name_;
    int quantity_;
    int placeId_;
};
