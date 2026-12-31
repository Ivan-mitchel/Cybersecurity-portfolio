#include "FarmManagementSystem.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <utility>

bool FarmManagementSystem::machineIdExists(int id) const {
    for (const auto& machine : machines_) {
        if (machine->getId() == id) {
            return true;
        }
    }
    return false;
}

bool FarmManagementSystem::employeeIdExists(int id) const {
    for (const auto& employee : employees_) {
        if (employee->getId() == id) {
            return true;
        }
    }
    return false;
}

bool FarmManagementSystem::fieldIdExists(int id) const {
    for (const auto& field : fields_) {
        if (field.getId() == id) {
            return true;
        }
    }
    return false;
}

bool FarmManagementSystem::cropIdExists(int id) const {
    for (const auto& crop : crops_) {
        if (crop.getId() == id) {
            return true;
        }
    }
    return false;
}

bool FarmManagementSystem::workRecordIdExists(int id) const {
    for (const auto& record : workRecords_) {
        if (record.getId() == id) {
            return true;
        }
    }
    return false;
}

void FarmManagementSystem::addMachine(std::unique_ptr<AgriculturalMachine> machine) {
    if (!machine) {
        throw std::invalid_argument("Указатель на технику не должен быть пустым.");
    }
    if (machineIdExists(machine->getId())) {
        throw std::invalid_argument("Техника с таким ID уже существует.");
    }
    machines_.push_back(std::move(machine));
}

void FarmManagementSystem::addEmployee(std::unique_ptr<Employee> employee) {
    if (!employee) {
        throw std::invalid_argument("Указатель на сотрудника не должен быть пустым.");
    }
    if (employeeIdExists(employee->getId())) {
        throw std::invalid_argument("Сотрудник с таким ID уже существует.");
    }
    employees_.push_back(std::move(employee));
}

void FarmManagementSystem::addField(const Field& field) {
    if (fieldIdExists(field.getId())) {
        throw std::invalid_argument("Поле с таким ID уже существует.");
    }
    fields_.push_back(field);
}

void FarmManagementSystem::addCrop(const Crop& crop) {
    if (cropIdExists(crop.getId())) {
        throw std::invalid_argument("Культура с таким ID уже существует.");
    }
    crops_.push_back(crop);
}

void FarmManagementSystem::addWorkRecord(const WorkRecord& record) {
    if (workRecordIdExists(record.getId())) {
        throw std::invalid_argument("Запись о работе с таким ID уже существует.");
    }

    const auto field = std::find_if(fields_.begin(), fields_.end(), [&](const Field& item) {
        return item.getId() == record.getFieldId();
    });
    if (field == fields_.end()) {
        throw std::invalid_argument("В записи указано несуществующее поле.");
    }
    if (!employeeIdExists(record.getEmployeeId())) {
        throw std::invalid_argument("В записи указан несуществующий сотрудник.");
    }
    if (!machineIdExists(record.getMachineId())) {
        throw std::invalid_argument("В записи указана несуществующая техника.");
    }
    if (record.getArea() > field->getArea()) {
        throw std::invalid_argument(
            "Обработанная площадь не может превышать площадь выбранного поля.");
    }

    workRecords_.push_back(record);
}

void FarmManagementSystem::listMachines() const {
    std::cout << "\n=== Сельскохозяйственная техника ===\n";
    for (const auto& machine : machines_) {
        machine->displayInfo();
    }
}

void FarmManagementSystem::listEmployees() const {
    std::cout << "\n=== Сотрудники ===\n";
    for (const auto& employee : employees_) {
        employee->displayInfo();
    }
}

void FarmManagementSystem::listFields() const {
    std::cout << "\n=== Поля ===\n";
    for (const auto& field : fields_) {
        field.displayInfo();
    }
}

void FarmManagementSystem::listCrops() const {
    std::cout << "\n=== Культуры ===\n";
    for (const auto& crop : crops_) {
        crop.displayInfo();
    }
}

void FarmManagementSystem::listWorkRecords() const {
    std::cout << "\n=== Записи о работах ===\n";
    for (const auto& record : workRecords_) {
        record.displayInfo();
    }
}

std::size_t FarmManagementSystem::machineCount() const {
    return machines_.size();
}

std::size_t FarmManagementSystem::employeeCount() const {
    return employees_.size();
}

std::size_t FarmManagementSystem::fieldCount() const {
    return fields_.size();
}

std::size_t FarmManagementSystem::cropCount() const {
    return crops_.size();
}

std::size_t FarmManagementSystem::workRecordCount() const {
    return workRecords_.size();
}

const std::vector<std::unique_ptr<AgriculturalMachine>>& FarmManagementSystem::machines() const {
    return machines_;
}

const std::vector<std::unique_ptr<Employee>>& FarmManagementSystem::employees() const {
    return employees_;
}

const std::vector<Field>& FarmManagementSystem::fields() const {
    return fields_;
}

const std::vector<Crop>& FarmManagementSystem::crops() const {
    return crops_;
}

const std::vector<WorkRecord>& FarmManagementSystem::workRecords() const {
    return workRecords_;
}

void FarmManagementSystem::clear() {
    machines_.clear();
    employees_.clear();
    fields_.clear();
    crops_.clear();
    workRecords_.clear();
}

double FarmManagementSystem::calculateExpectedHarvest(int fieldId, int cropId) const {
    const Field* selectedField = nullptr;
    const Crop* selectedCrop = nullptr;

    for (const auto& field : fields_) {
        if (field.getId() == fieldId) {
            selectedField = &field;
            break;
        }
    }
    for (const auto& crop : crops_) {
        if (crop.getId() == cropId) {
            selectedCrop = &crop;
            break;
        }
    }

    if (selectedField == nullptr) {
        throw std::invalid_argument("Поле с указанным ID не найдено.");
    }
    if (selectedCrop == nullptr) {
        throw std::invalid_argument("Культура с указанным ID не найдена.");
    }

    const double result = selectedField->getArea() * selectedCrop->getYield();
    if (!std::isfinite(result)) {
        throw std::overflow_error("Результат расчёта выходит за допустимый числовой диапазон.");
    }
    return result;
}
