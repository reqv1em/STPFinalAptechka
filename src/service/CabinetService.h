#pragma once

#include "repository/Repository.h"

class CabinetService {
public:
    explicit CabinetService(Repository& repository) : repository_(repository) {}

    void addPlace(std::string name);
    std::vector<StoragePlace> places();
    void addMedicine(std::string name, int quantity, int placeId);
    std::vector<Medicine> medicines();
    void editMedicine(int id, std::string name, int quantity, int placeId);
    void deleteMedicine(int id);

private:
    Repository& repository_;
};
