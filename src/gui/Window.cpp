#include "gui/Window.h"
#include "service/CabinetService.h"

#include <FL/Fl.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Hold_Browser.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Int_Input.H>
#include <FL/fl_ask.H>

#include <algorithm>
#include <charconv>
#include <cstring>

namespace {

class CabinetWindow final : public Fl_Double_Window {
public:
    explicit CabinetWindow(CabinetService& service)
        : Fl_Double_Window(720, 390, "Домашняя аптечка"), service_(service) {
        medicines_ = new Fl_Hold_Browser(15, 35, 430, 205, "Лекарства");
        places_ = new Fl_Hold_Browser(460, 35, 245, 205, "Места хранения");
        medicines_->align(FL_ALIGN_TOP_LEFT);
        places_->align(FL_ALIGN_TOP_LEFT);
        medicines_->format_char(0);
        places_->format_char(0);
        medicines_->callback([](Fl_Widget*, void* data) {
            static_cast<CabinetWindow*>(data)->showSelectedMedicine();
        }, this);

        name_ = new Fl_Input(115, 255, 330, 27, "Название");
        quantity_ = new Fl_Int_Input(115, 290, 100, 27, "Количество");

        addButton(15, 340, 125, "Добавить", &handleAction<&CabinetWindow::addMedicine>);
        addButton(150, 340, 145, "Сохранить", &handleAction<&CabinetWindow::editMedicine>);
        addButton(305, 340, 140, "Удалить", &handleAction<&CabinetWindow::deleteMedicine>);
        addButton(460, 255, 245, "Добавить место", &handleAction<&CabinetWindow::addPlace>);
        end();
        reload();
    }

private:
    template<void (CabinetWindow::*Action)()>
    static void handleAction(Fl_Widget*, void* data) {
        try {
            (static_cast<CabinetWindow*>(data)->*Action)();
        } catch (const std::exception& error) {
            fl_alert("%s", error.what());
        }
    }

    void addButton(int x, int y, int width, const char* label, Fl_Callback* callback) {
        auto* button = new Fl_Button(x, y, width, 29, label);
        button->callback(callback, this);
    }

    void reload(int preferredPlace = 0) {
        auto places = service_.places();
        auto medicines = service_.medicines();
        placeRows_ = std::move(places);
        medicineRows_ = std::move(medicines);

        places_->clear();
        for (const auto& place : placeRows_) {
            places_->add(place.name().c_str());
        }
        if (preferredPlace > 0) {
            selectPlace(preferredPlace);
        } else if (!placeRows_.empty()) {
            places_->value(1);
        }

        medicines_->clear();
        for (const auto& medicine : medicineRows_) {
            const auto place = std::find_if(placeRows_.begin(), placeRows_.end(), [&](const StoragePlace& item) {
                return item.id() == medicine.placeId();
            });
            const std::string location = place == placeRows_.end()
                ? "#" + std::to_string(medicine.placeId()) : place->name();
            const auto line = std::to_string(medicine.id()) + ". " + medicine.name() + " — "
                + std::to_string(medicine.quantity()) + " шт. — " + location;
            medicines_->add(line.c_str());
        }
        name_->value("");
        quantity_->value("");
    }

    void selectPlace(int id) {
        const auto place = std::find_if(placeRows_.begin(), placeRows_.end(), [id](const StoragePlace& item) {
            return item.id() == id;
        });
        places_->value(place == placeRows_.end() ? 0 : static_cast<int>(place - placeRows_.begin()) + 1);
    }

    void showSelectedMedicine() {
        if (medicines_->value() > 0) {
            const auto& medicine = medicineRows_[medicines_->value() - 1];
            name_->value(medicine.name().c_str());
            quantity_->value(std::to_string(medicine.quantity()).c_str());
            selectPlace(medicine.placeId());
        }
    }

    int selectedMedicineId() const {
        if (medicines_->value() == 0) {
            throw std::invalid_argument("Выберите лекарство в списке слева.");
        }
        return medicineRows_[medicines_->value() - 1].id();
    }

    int selectedPlaceId() const {
        if (places_->value() == 0) {
            throw std::invalid_argument("Добавьте или выберите место хранения в списке справа.");
        }
        return placeRows_[places_->value() - 1].id();
    }

    int readQuantity() const {
        const char* begin = quantity_->value();
        const char* end = begin + std::strlen(begin);
        int quantity = 0;
        const auto result = std::from_chars(begin, end, quantity);
        if (result.ec != std::errc{} || result.ptr != end || quantity < 0) {
            throw std::invalid_argument("Введите целое неотрицательное количество.");
        }
        return quantity;
    }

    void addPlace() {
        if (const char* name = fl_input("Название места хранения:", "")) {
            service_.addPlace(name);
            reload();
        }
    }

    void addMedicine() {
        const int placeId = selectedPlaceId();
        service_.addMedicine(name_->value(), readQuantity(), placeId);
        reload(placeId);
    }

    void editMedicine() {
        const int id = selectedMedicineId();
        const int placeId = selectedPlaceId();
        service_.editMedicine(id, name_->value(), readQuantity(), placeId);
        reload(placeId);
    }

    void deleteMedicine() {
        const int id = selectedMedicineId();
        if (fl_choice("Удалить выбранное лекарство?", "Отмена", "Удалить", nullptr) == 1) {
            service_.deleteMedicine(id);
            reload();
        }
    }

    CabinetService& service_;
    std::vector<Medicine> medicineRows_;
    std::vector<StoragePlace> placeRows_;
    Fl_Hold_Browser* medicines_;
    Fl_Hold_Browser* places_;
    Fl_Input* name_;
    Fl_Int_Input* quantity_;
};

}

int runWindow(CabinetService& service) {
    CabinetWindow window(service);
    window.show();
    return Fl::run();
}
