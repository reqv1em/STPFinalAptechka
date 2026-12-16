#include "cli/Menu.h"
#include "gui/Window.h"
#include "repository/PostgresRepository.h"
#include "service/CabinetService.h"

#include <exception>
#include <iostream>
#include <string_view>

int main(int argc, char* argv[]) {
    const bool cli = argc == 2 && std::string_view(argv[1]) == "--cli";
    if (argc != 1 && !cli) {
        std::cerr << "Использование: medicine_cabinet [--cli]\n";
        return 1;
    }

    try {
        PostgresRepository repository;
        CabinetService service(repository);
        if (cli) {
            runMenu(service);
            return 0;
        }
        return runWindow(service);
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}
