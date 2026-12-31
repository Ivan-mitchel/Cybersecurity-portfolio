#ifndef FARM_MANAGEMENT_SYSTEM_H
#define FARM_MANAGEMENT_SYSTEM_H

#include "AgriculturalMachine.h"
#include "Crop.h"
#include "Employee.h"
#include "Field.h"
#include "WorkRecord.h"

#include <memory>
#include <string>
#include <vector>

class FarmManagementSystem {
private:
    std::vector<std::unique_ptr<AgriculturalMachine>> machines_;
    std::vector<std::unique_ptr<Employee>> employees_;
    std::vector<Field> fields_;
    std::vector<Crop> crops_;
    std::vector<WorkRecord> workRecords_;

    bool machineIdExists(int id) const;
    bool employeeIdExists(int id) const;
    bool fieldIdExists(int id) const;
    bool cropIdExists(int id) const;
    bool workRecordIdExists(int id) const;

public:
    FarmManagementSystem() = default;
    FarmManagementSystem(const FarmManagementSystem&) = delete;
    FarmManagementSystem& operator=(const FarmManagementSystem&) = delete;
    FarmManagementSystem(FarmManagementSystem&&) noexcept = default;
    FarmManagementSystem& operator=(FarmManagementSystem&&) noexcept = default;

    void clear();

    void addMachine(std::unique_ptr<AgriculturalMachine> machine);
    void addEmployee(std::unique_ptr<Employee> employee);
    void addField(const Field& field);
    void addCrop(const Crop& crop);
    void addWorkRecord(const WorkRecord& record);

    void listMachines() const;
    void listEmployees() const;
    void listFields() const;
    void listCrops() const;
    void listWorkRecords() const;

    std::size_t machineCount() const;
    std::size_t employeeCount() const;
    std::size_t fieldCount() const;
    std::size_t cropCount() const;
    std::size_t workRecordCount() const;

    // Calculates the planned gross harvest for a selected field and crop (tonnes).
    double calculateExpectedHarvest(int fieldId, int cropId) const;

    const std::vector<std::unique_ptr<AgriculturalMachine>>& machines() const;
    const std::vector<std::unique_ptr<Employee>>& employees() const;
    const std::vector<Field>& fields() const;
    const std::vector<Crop>& crops() const;
    const std::vector<WorkRecord>& workRecords() const;
};

#endif
