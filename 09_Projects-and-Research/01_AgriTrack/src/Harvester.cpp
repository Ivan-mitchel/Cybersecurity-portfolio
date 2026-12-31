#include "Harvester.h"

#include <iostream>
#include <cmath>
#include <stdexcept>

Harvester::Harvester(
    int id,
    const std::string& model,
    int year,
    const std::string& condition,
    double headerWidth
)
    : AgriculturalMachine(id, model, year, condition), headerWidth_(headerWidth) {
    if (!std::isfinite(headerWidth_) || headerWidth_ <= 0.0) {
        throw std::invalid_argument("Ширина жатки должна быть конечным положительным числом.");
    }
}

double Harvester::getHeaderWidth() const { return headerWidth_; }

void Harvester::setHeaderWidth(double headerWidth) {
    if (!std::isfinite(headerWidth) || headerWidth <= 0.0) {
        throw std::invalid_argument("Ширина жатки должна быть конечным положительным числом.");
    }
    headerWidth_ = headerWidth;
}

void Harvester::displayInfo() const {
    std::cout << "Комбайн | ID: " << getId()
              << " | Модель: " << getModel()
              << " | Год выпуска: " << getYear()
              << " | Состояние: " << getCondition()
              << " | Ширина жатки: " << headerWidth_ << " м\n";
}
