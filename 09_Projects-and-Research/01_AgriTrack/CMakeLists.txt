cmake_minimum_required(VERSION 3.16)
project(AgriculturalIS LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_executable(AgriculturalIS
    src/main.cpp
    src/AgriculturalMachine.cpp
    src/Employee.cpp
    src/Tractor.cpp
    src/Harvester.cpp
    src/Seeder.cpp
    src/Agronomist.cpp
    src/MachineOperator.cpp
    src/Field.cpp
    src/Crop.cpp
    src/WorkRecord.cpp
    src/FarmManagementSystem.cpp
    src/FileStorage.cpp
)
target_include_directories(AgriculturalIS PRIVATE include)

# MSVC must interpret Russian string literals as UTF-8.
if(MSVC)
    target_compile_options(AgriculturalIS PRIVATE /utf-8 /W4 /permissive-)
else()
    target_compile_options(AgriculturalIS PRIVATE -Wall -Wextra -Wpedantic)
endif()
