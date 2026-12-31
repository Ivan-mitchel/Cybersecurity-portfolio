#include "Crop.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
bool isBlank(const std::string& value) {
    return value.find_first_not_of(" \t\n\r") == std::string::npos;
}
}

Crop::Crop(int id, const std::string& name, const std::string& season, double yield)
    : id_(id), name_(name), season_(season), yield_(yield) {
    if (id_ <= 0) throw std::invalid_argument("ID культуры должен быть положительным.");
    if (isBlank(name_)) throw std::invalid_argument("Название культуры не должно быть пустым.");
    if (isBlank(season_)) throw std::invalid_argument("Сезон культуры не должен быть пустым.");
    if (!std::isfinite(yield_) || yield_ <= 0.0)
        throw std::invalid_argument("Ожидаемая урожайность должна быть конечным положительным числом.");
}

int Crop::getId() const { return id_; }
const std::string& Crop::getName() const { return name_; }
const std::string& Crop::getSeason() const { return season_; }
double Crop::getYield() const { return yield_; }

void Crop::displayInfo() const {
    std::cout << "Культура | ID: " << id_ << " | Название: " << name_
              << " | Сезон: " << season_ << " | Ожидаемая урожайность: "
              << yield_ << " т/га\n";
}
