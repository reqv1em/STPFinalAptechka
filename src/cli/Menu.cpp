#include "cli/Menu.h"
#include "service/CabinetService.h"

#include <iostream>
#include <sstream>

namespace {

struct EndOfInput {};

std::string readLine(const char* prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw EndOfInput{};
    }
    return line;
}

int readNumber(const char* prompt, int minimum) {
    std::istringstream input(readLine(prompt));
    int value;
    char extra;
    if (!(input >> value) || (input >> extra) || value < minimum) {
        throw std::invalid_argument("Введите целое число от " + std::to_string(minimum) + ".");
    }
    return value;
}

void printPlaces(const std::vector<StoragePlace>& places) {
    if (places.empty()) {
        std::cout << "Мест хранения пока нет. Добавьте место через пункт 1.\n";
    }
    for (const auto& place : places) {
        std::cout << place.id() << ". " << place.name() << '\n';
    }
}

void enterMedicine(CabinetService& service, bool editing) {
    const auto places = service.places();
    printPlaces(places);
    if (places.empty()) {
        return;
    }

    const int id = editing ? readNumber("ID лекарства: ", 1) : 0;
    auto name = readLine("Название лекарства: ");
    const int quantity = readNumber("Количество (шт.): ", 0);
    const int placeId = readNumber("ID места хранения: ", 1);

    if (editing) {
        service.editMedicine(id, std::move(name), quantity, placeId);
        std::cout << "Лекарство обновлено.\n";
    } else {
        service.addMedicine(std::move(name), quantity, placeId);
        std::cout << "Лекарство добавлено.\n";
    }
}

void printMedicines(CabinetService& service) {
    const auto medicines = service.medicines();
    if (medicines.empty()) {
        std::cout << "В аптечке пока нет записей.\n";
    }
    for (const auto& medicine : medicines) {
        std::cout << medicine.id() << ". " << medicine.name() << " — "
                  << medicine.quantity() << " шт., место #" << medicine.placeId() << '\n';
    }
}

}

void runMenu(CabinetService& service) {
    std::cout << "Домашняя аптечка\n";
    while (true) {
        try {
            std::cout << "\n1. Добавить место хранения\n"
                         "2. Показать места хранения\n"
                         "3. Добавить лекарство\n"
                         "4. Показать лекарства\n"
                         "5. Редактировать лекарство\n"
                         "6. Удалить лекарство\n"
                         "0. Выйти\n";
            switch (readNumber("Выберите пункт: ", 0)) {
                case 0:
                    return;
                case 1:
                    service.addPlace(readLine("Название места хранения: "));
                    std::cout << "Место хранения добавлено.\n";
                    break;
                case 2:
                    printPlaces(service.places());
                    break;
                case 3:
                    enterMedicine(service, false);
                    break;
                case 4:
                    printMedicines(service);
                    break;
                case 5:
                    enterMedicine(service, true);
                    break;
                case 6:
                    service.deleteMedicine(readNumber("ID лекарства: ", 1));
                    std::cout << "Лекарство удалено.\n";
                    break;
                default:
                    std::cerr << "Ошибка: выберите пункт от 0 до 6.\n";
            }
        } catch (const EndOfInput&) {
            return;
        } catch (const std::exception& error) {
            std::cerr << "Ошибка: " << error.what() << '\n';
        }
    }
}
