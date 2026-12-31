#include "Seeder.h"

#include <iostream>
#include <cmath>
#include <stdexcept>

Seeder::Seeder(
    int id,
    const std::string& model,
    int year,
    const std::string& condition,
    double workingWidth
)
    : AgriculturalMachine(id, model, year, condition), workingWidth_(workingWidth) {
    if (!std::isfinite(workingWidth_) || workingWidth_ <= 0.0) {
        throw std::invalid_argument("Рабочая ширина сеялки должна быть конечным положительным числом.");
    }
}

double Seeder::getWorkingWidth() const { return workingWidth_; }

void Seeder::setWorkingWidth(double workingWidth) {
    if (!std::isfinite(workingWidth) || workingWidth <= 0.0) {
        throw std::invalid_argument("Рабочая ширина сеялки должна быть конечным положительным числом.");
    }
    workingWidth_ = workingWidth;
}

void Seeder::displayInfo() const {
    std::cout << "Сеялка | ID: " << getId()
              << " | Модель: " << getModel()
              << " | Год выпуска: " << getYear()
              << " | Состояние: " << getCondition()
              << " | Рабочая ширина: " << workingWidth_ << " м\n";
}
