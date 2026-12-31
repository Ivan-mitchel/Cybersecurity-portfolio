#include "AgriculturalMachine.h"

#include <stdexcept>

namespace {
bool isBlank(const std::string& value) {
    return value.find_first_not_of(" \t\n\r") == std::string::npos;
}
}

AgriculturalMachine::AgriculturalMachine(
    int id,
    const std::string& model,
    int year,
    const std::string& condition
)
    : id_(id), model_(model), year_(year), condition_(condition) {
    if (id_ <= 0) {
        throw std::invalid_argument("ID техники должен быть положительным.");
    }
    if (isBlank(model_)) {
        throw std::invalid_argument("Модель техники не должна быть пустой.");
    }
    if (year_ < 1900 || year_ > 2100) {
        throw std::invalid_argument("Год выпуска должен быть в диапазоне от 1900 до 2100.");
    }
    if (isBlank(condition_)) {
        throw std::invalid_argument("Техническое состояние не должно быть пустым.");
    }
}

int AgriculturalMachine::getId() const { return id_; }
const std::string& AgriculturalMachine::getModel() const { return model_; }
int AgriculturalMachine::getYear() const { return year_; }
const std::string& AgriculturalMachine::getCondition() const { return condition_; }

void AgriculturalMachine::setModel(const std::string& model) {
    if (isBlank(model)) {
        throw std::invalid_argument("Модель техники не должна быть пустой.");
    }
    model_ = model;
}

void AgriculturalMachine::setYear(int year) {
    if (year < 1900 || year > 2100) {
        throw std::invalid_argument("Год выпуска должен быть в диапазоне от 1900 до 2100.");
    }
    year_ = year;
}

void AgriculturalMachine::setCondition(const std::string& condition) {
    if (isBlank(condition)) {
        throw std::invalid_argument("Техническое состояние не должно быть пустым.");
    }
    condition_ = condition;
}
