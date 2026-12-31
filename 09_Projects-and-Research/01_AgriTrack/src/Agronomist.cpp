#include "Agronomist.h"

#include <iostream>
#include <stdexcept>

namespace {
bool isBlank(const std::string& value) {
    return value.find_first_not_of(" \t\n\r") == std::string::npos;
}
}

Agronomist::Agronomist(
    int id,
    const std::string& fullName,
    const std::string& position,
    const std::string& specialization
)
    : Employee(id, fullName, position), specialization_(specialization) {
    if (isBlank(specialization_)) {
        throw std::invalid_argument("Специализация агронома не должна быть пустой.");
    }
}

const std::string& Agronomist::getSpecialization() const { return specialization_; }

void Agronomist::setSpecialization(const std::string& specialization) {
    if (isBlank(specialization)) {
        throw std::invalid_argument("Специализация агронома не должна быть пустой.");
    }
    specialization_ = specialization;
}

void Agronomist::displayInfo() const {
    std::cout << "Агроном | ID: " << getId()
              << " | ФИО: " << getFullName()
              << " | Должность: " << getPosition()
              << " | Специализация: " << specialization_ << '\n';
}
