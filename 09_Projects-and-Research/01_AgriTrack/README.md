# AgriTrack — Agricultural Operations Management System

AgriTrack is a C++17 console application for managing core operational data of a small agricultural enterprise. It brings together information about machinery, employees, fields, crops and field-work records, validates relationships between entities, and calculates expected crop output.

## Features

- Manage agricultural machinery and employee records.
- Maintain field and crop information.
- Register field-work records linked to existing fields, employees and machinery.
- Validate identifiers, numeric input, dates and business constraints.
- Calculate expected crop output from field area and crop yield.
- Save and restore application data using structured text files.
- Reject invalid data files without partially replacing the current in-memory dataset.

## Domain model

The application includes AgriculturalMachine, Employee, Tractor, Harvester, Seeder, Agronomist, MachineOperator, Field, Crop and WorkRecord. FarmManagementSystem manages the collections and business rules, while FileStorage handles persistence.

## Technology

- C++17
- CMake
- Standard Template Library (STL)
- Object-oriented design and polymorphism
- Text-file persistence
- Automated smoke/regression test

## Build

Requirements: a C++17 compiler and CMake. From the directory containing CMakeLists.txt:

```bash
cmake -S . -B build
cmake --build build --config Release
```

On Windows, the project can be opened as a CMake folder in Microsoft Visual Studio with the C++ desktop development workload installed.

Run the executable from a working directory where it can create and read its data directory. See BUILD_INSTRUCTIONS_RU.txt for additional Windows guidance.

## Data storage

The application uses five text files: machines.txt, employees.txt, fields.txt, crops.txt and work_records.txt. Keep these files together when moving an existing dataset.

## Validation

The automated smoke/regression test covers startup, expected-yield calculation, invalid numeric input, duplicate identifiers, invalid calendar dates, field-area constraints, save/load round-trip and rejection of an invalid file header.

A test run in the available GCC 14.2 environment with C++17 completed successfully. The original project materials also record a successful x64-Debug build with Visual Studio/MSVC on the developer's Windows machine.

## Known limitations

- Console interface; no graphical or web UI.
- No authentication, role-based access control or audit trail.
- File writes are sequential rather than transactional.
- No concurrent multi-user access or scheduled backup.
- Editing and deletion workflows are not implemented in the current version.

## Project documentation

The documentation/ directory contains the project report and supporting screenshots.