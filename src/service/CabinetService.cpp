#include "service/CabinetService.h"

void CabinetService::addPlace(std::string name) {
    repository_.addPlace(StoragePlace(0, std::move(name)));
}

std::vector<StoragePlace> CabinetService::places() {
    return repository_.places();
}

void CabinetService::addMedicine(std::string name, int quantity, int placeId) {
    repository_.addMedicine(Medicine(0, std::move(name), quantity, placeId));
}

std::vector<Medicine> CabinetService::medicines() {
    return repository_.medicines();
}

void CabinetService::editMedicine(int id, std::string name, int quantity, int placeId) {
    if (!repository_.updateMedicine(Medicine(id, std::move(name), quantity, placeId))) {
        throw std::runtime_error("Лекарство с таким ID не найдено.");
    }
}

void CabinetService::deleteMedicine(int id) {
    if (!repository_.deleteMedicine(id)) {
        throw std::runtime_error("Лекарство с таким ID не найдено.");
    }
}
