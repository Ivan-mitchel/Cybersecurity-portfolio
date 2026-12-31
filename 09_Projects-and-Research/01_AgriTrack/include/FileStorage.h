#ifndef FILE_STORAGE_H
#define FILE_STORAGE_H

#include "FarmManagementSystem.h"
#include <string>

class FileStorage {
public:
    static bool save(const FarmManagementSystem& farm, const std::string& directory,
                     std::string& errorMessage);
    static bool load(FarmManagementSystem& farm, const std::string& directory,
                     std::string& errorMessage);
};

#endif
