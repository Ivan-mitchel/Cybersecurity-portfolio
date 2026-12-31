#ifndef AGRICULTURAL_MACHINE_H
#define AGRICULTURAL_MACHINE_H

#include <string>

class AgriculturalMachine {
private:
    int id_;
    std::string model_;
    int year_;
    std::string condition_;

public:
    AgriculturalMachine(
        int id,
        const std::string& model,
        int year,
        const std::string& condition
    );

    virtual ~AgriculturalMachine() = default;

    int getId() const;
    const std::string& getModel() const;
    int getYear() const;
    const std::string& getCondition() const;

    void setModel(const std::string& model);
    void setYear(int year);
    void setCondition(const std::string& condition);

    virtual void displayInfo() const = 0;
};

#endif
