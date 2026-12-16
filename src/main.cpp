#include "cli/Menu.h"
#include "repository/PostgresRepository.h"
#include "service/CabinetService.h"

#include <exception>
#include <iostream>

int main() {
    try {
        PostgresRepository repository;
        CabinetService service(repository);
        runMenu(service);
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}
