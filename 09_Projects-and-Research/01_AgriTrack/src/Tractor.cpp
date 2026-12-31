#include "Tractor.h"

#include <iostream>
#include <stdexcept>

Tractor::Tractor(
    int id,
    const std::string& model,
    int year,
    const std::string& condition,
    int horsepower
)
    : AgriculturalMachine(id, model, year, condition), horsepower_(horsepower) {
    if (horsepower_ <= 0) {
        throw std::invalid_argument("Мощность трактора должна быть положительным целым числом.");
    }
}

int Tractor::getHorsepower() const { return horsepower_; }

void Tractor::setHorsepower(int horsepower) {
    if (horsepower <= 0) {
        throw std::invalid_argument("Мощность трактора должна быть положительным целым числом.");
    }
    horsepower_ = horsepower;
}

void Tractor::displayInfo() const {
    std::cout << "Трактор | ID: " << getId()
              << " | Модель: " << getModel()
              << " | Год выпуска: " << getYear()
              << " | Состояние: " << getCondition()
              << " | Мощность: " << horsepower_ << " л.с.\n";
}
