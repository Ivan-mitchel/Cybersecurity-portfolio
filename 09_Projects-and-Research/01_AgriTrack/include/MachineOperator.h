#ifndef MACHINE_OPERATOR_H
#define MACHINE_OPERATOR_H

#include "Employee.h"

class MachineOperator : public Employee {
private:
    std::string qualification_;

public:
    MachineOperator(
        int id,
        const std::string& fullName,
        const std::string& position,
        const std::string& qualification
    );

    const std::string& getQualification() const;
    void setQualification(const std::string& qualification);

    void displayInfo() const override;
};

#endif
