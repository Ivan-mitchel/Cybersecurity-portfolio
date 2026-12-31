#ifndef TRACTOR_H
#define TRACTOR_H

#include "AgriculturalMachine.h"

class Tractor : public AgriculturalMachine {
private:
    int horsepower_;

public:
    Tractor(
        int id,
        const std::string& model,
        int year,
        const std::string& condition,
        int horsepower
    );

    int getHorsepower() const;
    void setHorsepower(int horsepower);

    void displayInfo() const override;
};

#endif
