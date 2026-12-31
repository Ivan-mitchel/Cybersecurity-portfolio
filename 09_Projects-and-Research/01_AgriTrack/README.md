# AgriTrack
### Agricultural Operations Management System

AgriTrack is a C++17 console application that models core operational records for a small agricultural enterprise. It brings together agricultural machinery, employees, fields, crops and field-work records in one application.

The project demonstrates object-oriented modelling, inheritance and polymorphism, input validation, relationship checks, file-based persistence and automated regression testing.

## Capabilities

- Maintain records for tractors, harvesters and seeders.
- Maintain employee records for agronomists and machine operators.
- Register fields, crops and field-work operations.
- Validate identifiers, numeric input, dates and references between records.
- Estimate expected crop output using field area × expected yield.
- Save and load application data from structured text files.
- Load data into a temporary model and replace the active dataset only after the complete set of files has been parsed and validated.

## Technology

| Area | Implementation |
|---|---|
| Language | C++17 |
| Build system | CMake |
| Standard library | STL, filesystem, streams, containers |
| Design | Object-oriented programming, inheritance, polymorphism |
| Persistence | Structured text files |
| Testing | Python smoke/regression test |

## Repository layout

```text
AgriTrack/
├── include/       # Class and interface declarations
├── src/           # Application implementation
├── tests/         # Automated smoke/regression test
├── docs/          # Project report
├── CMakeLists.txt
├── BUILD_INSTRUCTIONS_RU.txt
├── README.md
└── .gitignore
```

## Build

Requirements:
- C++17-compatible compiler
- CMake 3.16 or newer

Configure and build:

```bash
cmake -S . -B build
cmake --build build --config Release
```

On Windows, open the project directory in Visual Studio using **File → Open → Folder**. Visual Studio will configure the CMake project; select the `AgriculturalIS` target and build it. Detailed Windows notes are available in [BUILD_INSTRUCTIONS_RU.txt](BUILD_INSTRUCTIONS_RU.txt).

Run the executable from a working directory where it can create and access the `data/` directory.

## Data files

The application stores its dataset in five text files:

- `machines.txt`
- `employees.txt`
- `fields.txt`
- `crops.txt`
- `work_records.txt`

These files are created in the application's `data/` working directory when data is saved. Keep the five files together when transferring a saved dataset.

## Tests

Run the smoke/regression test against a built executable:

```bash
python tests/smoke_test.py <path-to-executable>
```

The test exercises application startup, expected-yield calculation, invalid numeric input, duplicate identifiers, invalid calendar dates, field-area constraints, save/load round-trip and rejection of an invalid data-file header.

A previous validation run in the available GCC 14.2 environment completed successfully. The original project notes also record a successful Visual Studio/MSVC x64-Debug build. These are recorded test results, not a claim that every compiler and platform has been independently verified.

## Design boundaries and known limitations

- The current interface is console-based.
- The application has no authentication, role-based permissions or audit log.
- It is designed for a single local user; concurrent access is not implemented.
- File updates are sequential and are not an atomic multi-file transaction.
- Editing and deletion workflows are not currently implemented.
- No automated backup or database server is included.

## Documentation

The project report is available in [docs/AgriTrack_Project_Report.docx](docs/AgriTrack_Project_Report.docx).

## Project status

This repository presents the current implementation and its supporting test/documentation materials. Features not listed above should be treated as outside the current scope.
