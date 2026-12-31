#include "Employee.h"

#include <stdexcept>

namespace {
bool isBlank(const std::string& value) {
    return value.find_first_not_of(" \t\n\r") == std::string::npos;
}
}

Employee::Employee(
    int id,
    const std::string& fullName,
    const std::string& position
)
    : id_(id), fullName_(fullName), position_(position) {
    if (id_ <= 0) {
        throw std::invalid_argument("ID сотрудника должен быть положительным.");
    }
    if (isBlank(fullName_)) {
        throw std::invalid_argument("ФИО сотрудника не должно быть пустым.");
    }
    if (isBlank(position_)) {
        throw std::invalid_argument("Должность не должна быть пустой.");
    }
}

int Employee::getId() const { return id_; }
const std::string& Employee::getFullName() const { return fullName_; }
const std::string& Employee::getPosition() const { return position_; }

void Employee::setFullName(const std::string& fullName) {
    if (isBlank(fullName)) {
        throw std::invalid_argument("ФИО сотрудника не должно быть пустым.");
    }
    fullName_ = fullName;
}

void Employee::setPosition(const std::string& position) {
    if (isBlank(position)) {
        throw std::invalid_argument("Должность не должна быть пустой.");
    }
    position_ = position;
}
