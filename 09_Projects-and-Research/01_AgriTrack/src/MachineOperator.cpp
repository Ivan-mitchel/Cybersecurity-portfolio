#include "MachineOperator.h"

#include <iostream>
#include <stdexcept>

namespace {
bool isBlank(const std::string& value) {
    return value.find_first_not_of(" \t\n\r") == std::string::npos;
}
}

MachineOperator::MachineOperator(
    int id,
    const std::string& fullName,
    const std::string& position,
    const std::string& qualification
)
    : Employee(id, fullName, position), qualification_(qualification) {
    if (isBlank(qualification_)) {
        throw std::invalid_argument("Квалификация механизатора не должна быть пустой.");
    }
}

const std::string& MachineOperator::getQualification() const { return qualification_; }

void MachineOperator::setQualification(const std::string& qualification) {
    if (isBlank(qualification)) {
        throw std::invalid_argument("Квалификация механизатора не должна быть пустой.");
    }
    qualification_ = qualification;
}

void MachineOperator::displayInfo() const {
    std::cout << "Механизатор | ID: " << getId()
              << " | ФИО: " << getFullName()
              << " | Должность: " << getPosition()
              << " | Квалификация: " << qualification_ << '\n';
}
