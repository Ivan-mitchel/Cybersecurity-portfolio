#ifndef FIELD_H
#define FIELD_H

#include <string>

class Field {
private:
    int id_;
    std::string name_;
    std::string soil_;
    double area_;

public:
    Field(int id, const std::string& name, double area, const std::string& soil);
    int getId() const;
    const std::string& getName() const;
    double getArea() const;
    const std::string& getSoil() const;
    void displayInfo() const;
};

#endif
