#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <string>

class Employee {
private:
    int id_;
    std::string fullName_;
    std::string position_;

public:
    Employee(
        int id,
        const std::string& fullName,
        const std::string& position
    );

    virtual ~Employee() = default;

    int getId() const;
    const std::string& getFullName() const;
    const std::string& getPosition() const;

    void setFullName(const std::string& fullName);
    void setPosition(const std::string& position);

    virtual void displayInfo() const = 0;
};

#endif
