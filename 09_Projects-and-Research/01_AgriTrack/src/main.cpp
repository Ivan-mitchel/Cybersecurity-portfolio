#include "Agronomist.h"
#include "FarmManagementSystem.h"
#include "FileStorage.h"
#include "Harvester.h"
#include "MachineOperator.h"
#include "Seeder.h"
#include "Tractor.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include <exception>
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <string>

namespace {
int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            throw std::runtime_error("Ввод завершён. Программа остановлена.");
        }
        std::istringstream input(line);
        int value{};
        char extra{};
        if ((input >> value) && !(input >> extra)) {
            return value;
        }
        std::cout << "Ошибка: введите целое число без дополнительных символов.\n";
    }
}
double readDouble(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            throw std::runtime_error("Ввод завершён. Программа остановлена.");
        }
        std::istringstream input(line);
        double value{};
        char extra{};
        if ((input >> value) && !(input >> extra) && std::isfinite(value)) {
            return value;
        }
        std::cout << "Ошибка: введите конечное число; для дробной части используйте точку.\n";
    }
}
std::string readText(const std::string& prompt) {
    std::string value;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, value)) {
            throw std::runtime_error("Ввод завершён. Программа остановлена.");
        }
        if (value.find_first_not_of(" \t\r\n") != std::string::npos) return value;
        std::cout << "Поле не может быть пустым.\n";
    }
}
void showCounts(const FarmManagementSystem& farm) {
    std::cout << "\n=== Сводка по объектам ===\n"
              << "Техника: " << farm.machineCount() << '\n'
              << "Сотрудники: " << farm.employeeCount() << '\n'
              << "Поля: " << farm.fieldCount() << '\n'
              << "Культуры: " << farm.cropCount() << '\n'
              << "Записи о работах: " << farm.workRecordCount() << '\n';
}
void addMachine(FarmManagementSystem& farm) {
    std::cout << "\nТип техники:\n1. Трактор\n2. Комбайн\n3. Сеялка\n";
    const int type = readInt("Выберите тип: ");
    const int id = readInt("ID техники: ");
    const std::string model = readText("Модель: ");
    const int year = readInt("Год выпуска: ");
    const std::string condition = readText("Техническое состояние: ");
    if (type == 1) {
        const int power = readInt("Мощность двигателя (л.с.): ");
        farm.addMachine(std::make_unique<Tractor>(id, model, year, condition, power));
    } else if (type == 2) {
        const double width = readDouble("Ширина жатки (м): ");
        farm.addMachine(std::make_unique<Harvester>(id, model, year, condition, width));
    } else if (type == 3) {
        const double width = readDouble("Рабочая ширина (м): ");
        farm.addMachine(std::make_unique<Seeder>(id, model, year, condition, width));
    } else {
        std::cout << "Неизвестный тип техники. Добавление отменено.\n";
        return;
    }
    std::cout << "Техника успешно добавлена. Не забудьте сохранить данные (пункт 10).\n";
}
void addEmployee(FarmManagementSystem& farm) {
    std::cout << "\nТип сотрудника:\n1. Агроном\n2. Механизатор\n";
    const int type = readInt("Выберите тип: ");
    const int id = readInt("ID сотрудника: ");
    const std::string name = readText("ФИО сотрудника: ");
    const std::string position = readText("Должность: ");
    if (type == 1) {
        const std::string specialization = readText("Специализация: ");
        farm.addEmployee(std::make_unique<Agronomist>(id, name, position, specialization));
    } else if (type == 2) {
        const std::string qualification = readText("Квалификация: ");
        farm.addEmployee(std::make_unique<MachineOperator>(id, name, position, qualification));
    } else {
        std::cout << "Неизвестный тип сотрудника. Добавление отменено.\n";
        return;
    }
    std::cout << "Сотрудник успешно добавлен. Не забудьте сохранить данные (пункт 10).\n";
}

void addField(FarmManagementSystem& farm) {
    int id = readInt("ID поля: ");
    std::string name = readText("Название поля: ");
    double area = readDouble("Площадь в гектарах: ");
    std::string soil = readText("Тип почвы: ");
    farm.addField(Field(id, name, area, soil));
    std::cout << "Поле добавлено.\n";
}
void addCrop(FarmManagementSystem& farm) {
    int id = readInt("ID культуры: ");
    std::string name = readText("Название культуры: ");
    std::string season = readText("Сезон: ");
    double yield = readDouble("Ожидаемая урожайность (т/га): ");
    farm.addCrop(Crop(id, name, season, yield));
    std::cout << "Культура добавлена.\n";
}
void addWork(FarmManagementSystem& farm) {
    int id = readInt("ID записи о работе: ");
    int field = readInt("ID существующего поля: ");
    int employee = readInt("ID существующего сотрудника: ");
    int machine = readInt("ID существующей техники: ");
    std::string type = readText("Вид работы: ");
    std::string date = readText("Дата (ГГГГ-ММ-ДД): ");
    double area = readDouble("Обработанная площадь в гектарах: ");
    bool fieldFound = false;
    double fieldArea = 0.0;
    for (const auto& item : farm.fields()) {
        if (item.getId() == field) {
            fieldFound = true;
            fieldArea = item.getArea();
            break;
        }
    }
    if (!fieldFound) {
        throw std::invalid_argument("Поле с указанным ID не найдено.");
    }
    if (area > fieldArea) {
        throw std::invalid_argument("Обработанная площадь не может превышать площадь выбранного поля.");
    }
    farm.addWorkRecord(WorkRecord(id, field, employee, machine, type, date, area));
    std::cout << "Запись о работе добавлена.\n";
}

void calculateHarvest(const FarmManagementSystem& farm) {
    if (farm.fieldCount() == 0) {
        std::cout << "Нет полей для расчёта. Сначала добавьте поле.\n";
        return;
    }
    if (farm.cropCount() == 0) {
        std::cout << "Нет культур для расчёта. Сначала добавьте культуру.\n";
        return;
    }

    std::cout << "\n=== Поля, доступные для расчёта ===\n";
    farm.listFields();
    std::cout << "\n=== Культуры, доступные для расчёта ===\n";
    farm.listCrops();

    const int fieldId = readInt("Введите ID поля: ");
    const int cropId = readInt("Введите ID культуры: ");
    const double harvest = farm.calculateExpectedHarvest(fieldId, cropId);

    std::cout << "\n=== Расчёт ожидаемого валового сбора ===\n";
    std::cout << "Площадь поля и ожидаемая урожайность используются для плановой оценки.\n";
    std::cout << "Ожидаемый валовой сбор: " << harvest << " т.\n";
    std::cout << "Формула: площадь поля (га) x урожайность культуры (т/га).\n";
    std::cout << "Результат является плановой оценкой, а не гарантией фактического урожая.\n";
}

void printMenu() {
    std::cout << "\n========== УПРАВЛЕНИЕ ХОЗЯЙСТВОМ ==========\n"
              << "1. Просмотреть сельскохозяйственную технику\n"
              << "2. Просмотреть сотрудников\n"
              << "3. Просмотреть поля\n"
              << "4. Просмотреть культуры\n"
              << "5. Просмотреть записи о работах\n"
              << "6. Показать количество объектов\n"
              << "7. Добавить поле\n"
              << "8. Добавить культуру\n"
              << "9. Добавить запись о работе\n"
              << "10. Сохранить данные\n"
              << "11. Загрузить данные\n"
              << "12. Добавить сельскохозяйственную технику\n"
              << "13. Добавить сотрудника\n"
              << "14. Рассчитать ожидаемый валовой сбор\n"
              << "0. Выход\n";
}
}

int main() {
#ifdef _WIN32
    // Make UTF-8 Russian text display correctly in the Windows console.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    FarmManagementSystem farm;
    std::string error;
    // Load existing data when possible. If there are no files yet, seed the first-run dataset.
    if (!FileStorage::load(farm, "data", error)) {
        farm.addMachine(std::make_unique<Tractor>(1, "Беларус-82.1", 2021, "Хорошее", 81));
        farm.addMachine(std::make_unique<Harvester>(2, "Полесье GS12", 2020, "Хорошее", 6.0));
        farm.addMachine(std::make_unique<Seeder>(3, "Amazone D9", 2022, "Отличное", 3.0));
        farm.addEmployee(std::make_unique<Agronomist>(1, "Иван Петров", "Агроном", "Зерновые культуры"));
        farm.addEmployee(std::make_unique<MachineOperator>(2, "Алексей Смирнов", "Механизатор", "Категория B"));
        farm.addField(Field(1, "Северное поле", 42.5, "Суглинистая"));
        farm.addCrop(Crop(1, "Пшеница", "Яровой", 4.2));
        farm.addCrop(Crop(2, "Ячмень", "Яровой", 3.6));
        farm.addWorkRecord(WorkRecord(1, 1, 2, 1, "Вспашка", "2026-04-12", 18.0));
        std::cout << "Не удалось загрузить сохранённые данные; загружен демонстрационный набор.\n";
    } else {
        std::cout << "Сохранённые данные успешно загружены.\n";
    }

    while (true) {
        printMenu();
        try {
            const int choice = readInt("Выберите пункт меню: ");
            switch (choice) {
            case 1: farm.listMachines(); break;
            case 2: farm.listEmployees(); break;
            case 3: farm.listFields(); break;
            case 4: farm.listCrops(); break;
            case 5: farm.listWorkRecords(); break;
            case 6: showCounts(farm); break;
            case 7: addField(farm); break;
            case 8: addCrop(farm); break;
            case 9: addWork(farm); break;
            case 10:
                if (FileStorage::save(farm, "data", error))
                    std::cout << "Данные успешно сохранены.\n";
                else std::cout << "Ошибка сохранения: " << error << '\n';
                break;
            case 11:
                if (FileStorage::load(farm, "data", error))
                    std::cout << "Данные успешно загружены.\n";
                else std::cout << "Ошибка загрузки: " << error << '\n';
                break;
            case 12: addMachine(farm); break;
            case 13: addEmployee(farm); break;
            case 14: calculateHarvest(farm); break;
            case 0:
                std::cout << "Выход. Не забудьте сохранить изменения перед завершением работы.\n";
                return 0;
            default: std::cout << "Неизвестный пункт. Выберите номер из меню.\n"; break;
            }
        } catch (const std::exception& e) {
            std::cout << "Не удалось выполнить операцию: " << e.what() << '\n';
            if (!std::cin) {
                std::cout << "Завершение программы из-за отсутствия ввода.\n";
                return 1;
            }
        }
    }
}
