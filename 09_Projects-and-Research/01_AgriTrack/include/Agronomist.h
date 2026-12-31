#ifndef AGRONOMIST_H
#define AGRONOMIST_H

#include "Employee.h"

class Agronomist : public Employee {
private:
    std::string specialization_;

public:
    Agronomist(
        int id,
        const std::string& fullName,
        const std::string& position,
        const std::string& specialization
    );

    const std::string& getSpecialization() const;
    void setSpecialization(const std::string& specialization);

    void displayInfo() const override;
};

#endif
