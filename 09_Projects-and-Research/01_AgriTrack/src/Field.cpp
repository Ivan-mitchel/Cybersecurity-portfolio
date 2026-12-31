#include "Field.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
bool isBlank(const std::string& value) {
    return value.find_first_not_of(" \t\n\r") == std::string::npos;
}
}

Field::Field(int id, const std::string& name, double area, const std::string& soil)
    : id_(id), name_(name), soil_(soil), area_(area) {
    if (id_ <= 0) throw std::invalid_argument("ID поля должен быть положительным.");
    if (isBlank(name_)) throw std::invalid_argument("Название поля не должно быть пустым.");
    if (!std::isfinite(area_) || area_ <= 0.0)
        throw std::invalid_argument("Площадь поля должна быть конечным положительным числом.");
    if (isBlank(soil_)) throw std::invalid_argument("Тип почвы не должен быть пустым.");
}

int Field::getId() const { return id_; }
const std::string& Field::getName() const { return name_; }
double Field::getArea() const { return area_; }
const std::string& Field::getSoil() const { return soil_; }

void Field::displayInfo() const {
    std::cout << "Поле | ID: " << id_ << " | Название: " << name_
              << " | Площадь: " << area_ << " га | Тип почвы: " << soil_ << '\n';
}
