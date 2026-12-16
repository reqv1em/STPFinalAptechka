#pragma once

#include "domain/Medicine.h"
#include "domain/StoragePlace.h"

#include <vector>

class Repository {
public:
    virtual ~Repository() = default;

    virtual void addPlace(const StoragePlace& place) = 0;
    virtual std::vector<StoragePlace> places() = 0;
    virtual void addMedicine(const Medicine& medicine) = 0;
    virtual std::vector<Medicine> medicines() = 0;
    virtual bool updateMedicine(const Medicine& medicine) = 0;
    virtual bool deleteMedicine(int id) = 0;
};
