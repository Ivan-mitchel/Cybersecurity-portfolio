#ifndef SEEDER_H
#define SEEDER_H

#include "AgriculturalMachine.h"

class Seeder : public AgriculturalMachine {
private:
    double workingWidth_;

public:
    Seeder(
        int id,
        const std::string& model,
        int year,
        const std::string& condition,
        double workingWidth
    );

    double getWorkingWidth() const;
    void setWorkingWidth(double workingWidth);

    void displayInfo() const override;
};

#endif
