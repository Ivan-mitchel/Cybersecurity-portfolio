#ifndef CROP_H
#define CROP_H

#include <string>

class Crop {
private:
    int id_;
    std::string name_;
    std::string season_;
    double yield_;

public:
    Crop(int id, const std::string& name, const std::string& season, double yield);
    int getId() const;
    const std::string& getName() const;
    const std::string& getSeason() const;
    double getYield() const;
    void displayInfo() const;
};

#endif
