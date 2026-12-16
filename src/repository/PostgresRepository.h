#pragma once

#include "repository/Repository.h"

#include <libpq-fe.h>

#include <initializer_list>
#include <memory>
#include <string>

class PostgresRepository final : public Repository {
public:
    PostgresRepository();

    void addPlace(const StoragePlace& place) override;
    std::vector<StoragePlace> places() override;
    void addMedicine(const Medicine& medicine) override;
    std::vector<Medicine> medicines() override;
    bool updateMedicine(const Medicine& medicine) override;
    bool deleteMedicine(int id) override;

private:
    using Result = std::unique_ptr<PGresult, decltype(&PQclear)>;

    Result query(const char* sql, std::initializer_list<std::string> parameters = {});

    std::unique_ptr<PGconn, decltype(&PQfinish)> connection_;
};
