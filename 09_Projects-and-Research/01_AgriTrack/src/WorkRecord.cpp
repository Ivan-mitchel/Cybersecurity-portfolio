#include "WorkRecord.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
bool isBlank(const std::string& value) {
    return value.find_first_not_of(" \t\n\r") == std::string::npos;
}

bool isValidIsoDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
    for (std::size_t i = 0; i < date.size(); ++i) {
        if (i == 4 || i == 7) continue;
        if (date[i] < '0' || date[i] > '9') return false;
    }
    const int year = std::stoi(date.substr(0, 4));
    const int month = std::stoi(date.substr(5, 2));
    const int day = std::stoi(date.substr(8, 2));
    if (year < 1900 || month < 1 || month > 12) return false;
    static const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[month - 1];
    const bool leap = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
    if (month == 2 && leap) maxDay = 29;
    return day >= 1 && day <= maxDay;
}
}

WorkRecord::WorkRecord(int id, int fieldId, int employeeId, int machineId,
                       const std::string& type, const std::string& date, double area)
    : id_(id), fieldId_(fieldId), employeeId_(employeeId), machineId_(machineId),
      type_(type), date_(date), area_(area) {
    if (id_ <= 0) throw std::invalid_argument("ID записи должен быть положительным.");
    if (fieldId_ <= 0 || employeeId_ <= 0 || machineId_ <= 0)
        throw std::invalid_argument("ID поля, сотрудника и техники должны быть положительными.");
    if (isBlank(type_)) throw std::invalid_argument("Вид работы не должен быть пустым.");
    if (!isValidIsoDate(date_))
        throw std::invalid_argument("Дата должна существовать и иметь формат ГГГГ-ММ-ДД.");
    if (!std::isfinite(area_) || area_ <= 0.0)
        throw std::invalid_argument("Обработанная площадь должна быть конечным положительным числом.");
}

int WorkRecord::getId() const { return id_; }
int WorkRecord::getFieldId() const { return fieldId_; }
int WorkRecord::getEmployeeId() const { return employeeId_; }
int WorkRecord::getMachineId() const { return machineId_; }
const std::string& WorkRecord::getType() const { return type_; }
const std::string& WorkRecord::getDate() const { return date_; }
double WorkRecord::getArea() const { return area_; }

void WorkRecord::displayInfo() const {
    std::cout << "Запись о работе | ID: " << id_ << " | ID поля: " << fieldId_
              << " | ID сотрудника: " << employeeId_ << " | ID техники: " << machineId_
              << " | Работа: " << type_ << " | Дата: " << date_
              << " | Площадь: " << area_ << " га\n";
}
