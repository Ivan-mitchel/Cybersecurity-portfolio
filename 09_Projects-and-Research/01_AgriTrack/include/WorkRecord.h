#ifndef WORK_RECORD_H
#define WORK_RECORD_H

#include <string>

class WorkRecord {
private:
    int id_;
    int fieldId_;
    int employeeId_;
    int machineId_;
    std::string type_;
    std::string date_;
    double area_;

public:
    WorkRecord(int id, int fieldId, int employeeId, int machineId,
               const std::string& type, const std::string& date, double area);
    int getId() const;
    int getFieldId() const;
    int getEmployeeId() const;
    int getMachineId() const;
    const std::string& getType() const;
    const std::string& getDate() const;
    double getArea() const;
    void displayInfo() const;
};

#endif
