#include "repository/PostgresRepository.h"

#include <stdexcept>
#include <string_view>

PostgresRepository::PostgresRepository()
    : connection_(PQconnectdb(""), PQfinish) {
    if (!connection_) {
        throw std::runtime_error("Не удалось создать подключение к PostgreSQL.");
    }
    if (PQstatus(connection_.get()) != CONNECTION_OK) {
        throw std::runtime_error(
            std::string("Не удалось подключиться к PostgreSQL: ") + PQerrorMessage(connection_.get()));
    }
}

PostgresRepository::Result PostgresRepository::query(
    const char* sql, std::initializer_list<std::string> parameters) {
    std::vector<const char*> values;
    for (const auto& parameter : parameters) {
        values.push_back(parameter.c_str());
    }

    Result result(PQexecParams(connection_.get(), sql, static_cast<int>(values.size()),
                               nullptr, values.data(), nullptr, nullptr, 0), PQclear);
    if (!result) {
        throw std::runtime_error(std::string("Ошибка PostgreSQL: ") + PQerrorMessage(connection_.get()));
    }
    const auto status = PQresultStatus(result.get());
    if (status != PGRES_TUPLES_OK && status != PGRES_COMMAND_OK) {
        const char* code = PQresultErrorField(result.get(), PG_DIAG_SQLSTATE);
        if (code && std::string_view(code) == "23503") {
            throw std::runtime_error("Место хранения с таким ID не найдено.");
        }
        if (code && std::string_view(code) == "23505") {
            throw std::runtime_error("Место хранения с таким названием уже есть.");
        }
        throw std::runtime_error(std::string("Ошибка PostgreSQL: ") + PQresultErrorMessage(result.get()));
    }
    return result;
}

void PostgresRepository::addPlace(const StoragePlace& place) {
    query("INSERT INTO storage_places (name) VALUES ($1)", {place.name()});
}

std::vector<StoragePlace> PostgresRepository::places() {
    const auto result = query("SELECT id, name FROM storage_places ORDER BY id");
    std::vector<StoragePlace> places;
    for (int row = 0; row < PQntuples(result.get()); ++row) {
        places.emplace_back(std::stoi(PQgetvalue(result.get(), row, 0)),
                            PQgetvalue(result.get(), row, 1));
    }
    return places;
}

void PostgresRepository::addMedicine(const Medicine& medicine) {
    query("INSERT INTO medicines (name, quantity, place_id) VALUES ($1, $2, $3)",
          {medicine.name(), std::to_string(medicine.quantity()), std::to_string(medicine.placeId())});
}

std::vector<Medicine> PostgresRepository::medicines() {
    const auto result = query("SELECT id, name, quantity, place_id FROM medicines ORDER BY id");
    std::vector<Medicine> medicines;
    for (int row = 0; row < PQntuples(result.get()); ++row) {
        medicines.emplace_back(std::stoi(PQgetvalue(result.get(), row, 0)),
                               PQgetvalue(result.get(), row, 1),
                               std::stoi(PQgetvalue(result.get(), row, 2)),
                               std::stoi(PQgetvalue(result.get(), row, 3)));
    }
    return medicines;
}

bool PostgresRepository::updateMedicine(const Medicine& medicine) {
    const auto result = query(
        "UPDATE medicines SET name = $1, quantity = $2, place_id = $3 WHERE id = $4 RETURNING id",
        {medicine.name(), std::to_string(medicine.quantity()), std::to_string(medicine.placeId()),
         std::to_string(medicine.id())});
    return PQntuples(result.get()) == 1;
}

bool PostgresRepository::deleteMedicine(int id) {
    const auto result = query("DELETE FROM medicines WHERE id = $1 RETURNING id", {std::to_string(id)});
    return PQntuples(result.get()) == 1;
}
