#ifndef HARVESTER_H
#define HARVESTER_H

#include "AgriculturalMachine.h"

class Harvester : public AgriculturalMachine {
private:
    double headerWidth_;

public:
    Harvester(
        int id,
        const std::string& model,
        int year,
        const std::string& condition,
        double headerWidth
    );

    double getHeaderWidth() const;
    void setHeaderWidth(double headerWidth);

    void displayInfo() const override;
};

#endif
