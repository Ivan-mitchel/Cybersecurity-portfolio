#include "FileStorage.h"

#include "Agronomist.h"
#include "Harvester.h"
#include "MachineOperator.h"
#include "Seeder.h"
#include "Tractor.h"

#include <exception>
#include <filesystem>
#include <fstream>
#include <locale>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

std::string cleanText(std::string value) {
    for (char& character : value) {
        if (character == '|') {
            character = '/';
        } else if (character == '\n' || character == '\r') {
            character = ' ';
        }
    }
    return value;
}

std::vector<std::string> splitLine(const std::string& line) {
    std::vector<std::string> fields;
    std::istringstream stream(line);
    std::string part;

    while (std::getline(stream, part, '|')) {
        fields.push_back(part);
    }
    if (!line.empty() && line.back() == '|') {
        fields.emplace_back();
    }
    return fields;
}

template <typename T>
T parseNumber(const std::string& value, const char* fieldName) {
    std::istringstream input(value);
    input.imbue(std::locale::classic());

    T result{};
    char extra{};
    if (!(input >> result) || (input >> extra)) {
        throw std::runtime_error(
            std::string("Некорректное числовое значение в поле ") + fieldName + ": " + value);
    }
    return result;
}

std::ifstream openData(const std::filesystem::path& path, const std::string& expectedHeader) {
    std::ifstream input(path);
    input.imbue(std::locale::classic());
    if (!input) {
        throw std::runtime_error("Не удалось открыть файл данных: " + path.string());
    }

    std::string firstLine;
    if (!std::getline(input, firstLine) || firstLine != expectedHeader) {
        throw std::runtime_error("Неверный заголовок файла данных: " + path.string());
    }
    return input;
}

} // namespace

bool FileStorage::save(const FarmManagementSystem& farm,
                       const std::string& directory,
                       std::string& errorMessage) {
    namespace fs = std::filesystem;

    try {
        fs::create_directories(directory);
        const fs::path root(directory);

        std::ofstream machines(root / "machines.txt", std::ios::trunc);
        std::ofstream employees(root / "employees.txt", std::ios::trunc);
        std::ofstream fields(root / "fields.txt", std::ios::trunc);
        std::ofstream crops(root / "crops.txt", std::ios::trunc);
        std::ofstream records(root / "work_records.txt", std::ios::trunc);

        machines.imbue(std::locale::classic());
        employees.imbue(std::locale::classic());
        fields.imbue(std::locale::classic());
        crops.imbue(std::locale::classic());
        records.imbue(std::locale::classic());

        if (!machines || !employees || !fields || !crops || !records) {
            errorMessage = "Не удалось открыть один или несколько файлов для записи.";
            return false;
        }

        machines << "type|id|model|year|condition|specific_value\n";
        for (const auto& item : farm.machines()) {
            if (const auto* tractor = dynamic_cast<const Tractor*>(item.get())) {
                machines << "Tractor|" << tractor->getId() << '|'
                         << cleanText(tractor->getModel()) << '|' << tractor->getYear() << '|'
                         << cleanText(tractor->getCondition()) << '|'
                         << tractor->getHorsepower() << '\n';
            } else if (const auto* harvester = dynamic_cast<const Harvester*>(item.get())) {
                machines << "Harvester|" << harvester->getId() << '|'
                         << cleanText(harvester->getModel()) << '|' << harvester->getYear() << '|'
                         << cleanText(harvester->getCondition()) << '|'
                         << harvester->getHeaderWidth() << '\n';
            } else if (const auto* seeder = dynamic_cast<const Seeder*>(item.get())) {
                machines << "Seeder|" << seeder->getId() << '|'
                         << cleanText(seeder->getModel()) << '|' << seeder->getYear() << '|'
                         << cleanText(seeder->getCondition()) << '|'
                         << seeder->getWorkingWidth() << '\n';
            }
        }

        employees << "type|id|full_name|position|specific_value\n";
        for (const auto& item : farm.employees()) {
            if (const auto* agronomist = dynamic_cast<const Agronomist*>(item.get())) {
                employees << "Agronomist|" << agronomist->getId() << '|'
                          << cleanText(agronomist->getFullName()) << '|'
                          << cleanText(agronomist->getPosition()) << '|'
                          << cleanText(agronomist->getSpecialization()) << '\n';
            } else if (const auto* operatorEmployee = dynamic_cast<const MachineOperator*>(item.get())) {
                employees << "MachineOperator|" << operatorEmployee->getId() << '|'
                          << cleanText(operatorEmployee->getFullName()) << '|'
                          << cleanText(operatorEmployee->getPosition()) << '|'
                          << cleanText(operatorEmployee->getQualification()) << '\n';
            }
        }

        fields << "id|name|area_hectares|soil_type\n";
        for (const auto& field : farm.fields()) {
            fields << field.getId() << '|' << cleanText(field.getName()) << '|'
                   << field.getArea() << '|' << cleanText(field.getSoil()) << '\n';
        }

        crops << "id|name|season|expected_yield\n";
        for (const auto& crop : farm.crops()) {
            crops << crop.getId() << '|' << cleanText(crop.getName()) << '|'
                  << cleanText(crop.getSeason()) << '|' << crop.getYield() << '\n';
        }

        records << "id|field_id|employee_id|machine_id|work_type|date|area\n";
        for (const auto& record : farm.workRecords()) {
            records << record.getId() << '|' << record.getFieldId() << '|'
                    << record.getEmployeeId() << '|' << record.getMachineId() << '|'
                    << cleanText(record.getType()) << '|' << cleanText(record.getDate()) << '|'
                    << record.getArea() << '\n';
        }

        if (!machines || !employees || !fields || !crops || !records) {
            errorMessage = "При сохранении данных произошла ошибка записи.";
            return false;
        }

        errorMessage.clear();
        return true;
    } catch (const std::exception& error) {
        errorMessage = error.what();
        return false;
    }
}

bool FileStorage::load(FarmManagementSystem& farm,
                       const std::string& directory,
                       std::string& errorMessage) {
    namespace fs = std::filesystem;

    try {
        const fs::path root(directory);
        FarmManagementSystem loaded;

        {
            auto input = openData(root / "machines.txt",
                                  "type|id|model|year|condition|specific_value");
            std::string line;
            while (std::getline(input, line)) {
                if (line.empty()) {
                    continue;
                }
                const auto fields = splitLine(line);
                if (fields.size() != 6) {
                    throw std::runtime_error("Некорректная строка в machines.txt");
                }

                const int id = parseNumber<int>(fields[1], "ID техники");
                const int year = parseNumber<int>(fields[3], "год выпуска техники");
                if (fields[0] == "Tractor") {
                    loaded.addMachine(std::make_unique<Tractor>(
                        id, fields[2], year, fields[4], parseNumber<int>(fields[5], "мощность трактора")));
                } else if (fields[0] == "Harvester") {
                    loaded.addMachine(std::make_unique<Harvester>(
                        id, fields[2], year, fields[4], parseNumber<double>(fields[5], "ширина жатки")));
                } else if (fields[0] == "Seeder") {
                    loaded.addMachine(std::make_unique<Seeder>(
                        id, fields[2], year, fields[4], parseNumber<double>(fields[5], "рабочая ширина сеялки")));
                } else {
                    throw std::runtime_error("Неизвестный тип техники: " + fields[0]);
                }
            }
        }

        {
            auto input = openData(root / "employees.txt",
                                  "type|id|full_name|position|specific_value");
            std::string line;
            while (std::getline(input, line)) {
                if (line.empty()) {
                    continue;
                }
                const auto fields = splitLine(line);
                if (fields.size() != 5) {
                    throw std::runtime_error("Некорректная строка в employees.txt");
                }

                const int id = parseNumber<int>(fields[1], "ID сотрудника");
                if (fields[0] == "Agronomist") {
                    loaded.addEmployee(std::make_unique<Agronomist>(id, fields[2], fields[3], fields[4]));
                } else if (fields[0] == "MachineOperator") {
                    loaded.addEmployee(std::make_unique<MachineOperator>(id, fields[2], fields[3], fields[4]));
                } else {
                    throw std::runtime_error("Неизвестный тип сотрудника: " + fields[0]);
                }
            }
        }

        {
            auto input = openData(root / "fields.txt", "id|name|area_hectares|soil_type");
            std::string line;
            while (std::getline(input, line)) {
                if (line.empty()) {
                    continue;
                }
                const auto fields = splitLine(line);
                if (fields.size() != 4) {
                    throw std::runtime_error("Некорректная строка в fields.txt");
                }
                loaded.addField(Field(parseNumber<int>(fields[0], "ID поля"), fields[1],
                                      parseNumber<double>(fields[2], "площадь поля"), fields[3]));
            }
        }

        {
            auto input = openData(root / "crops.txt", "id|name|season|expected_yield");
            std::string line;
            while (std::getline(input, line)) {
                if (line.empty()) {
                    continue;
                }
                const auto fields = splitLine(line);
                if (fields.size() != 4) {
                    throw std::runtime_error("Некорректная строка в crops.txt");
                }
                loaded.addCrop(Crop(parseNumber<int>(fields[0], "ID культуры"), fields[1], fields[2],
                                    parseNumber<double>(fields[3], "урожайность культуры")));
            }
        }

        {
            auto input = openData(root / "work_records.txt",
                                  "id|field_id|employee_id|machine_id|work_type|date|area");
            std::string line;
            while (std::getline(input, line)) {
                if (line.empty()) {
                    continue;
                }
                const auto fields = splitLine(line);
                if (fields.size() != 7) {
                    throw std::runtime_error("Некорректная строка в work_records.txt");
                }
                loaded.addWorkRecord(WorkRecord(
                    parseNumber<int>(fields[0], "ID записи о работе"),
                    parseNumber<int>(fields[1], "ID поля в записи о работе"),
                    parseNumber<int>(fields[2], "ID сотрудника в записи о работе"),
                    parseNumber<int>(fields[3], "ID техники в записи о работе"),
                    fields[4], fields[5], parseNumber<double>(fields[6], "площадь в записи о работе")));
            }
        }

        // Replace the current dataset only after every file and relationship has been validated.
        farm = std::move(loaded);
        errorMessage.clear();
        return true;
    } catch (const std::exception& error) {
        errorMessage = error.what();
        return false;
    }
}
