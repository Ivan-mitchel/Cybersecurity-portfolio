# Library Data Management and Analysis in Microsoft Excel

**Project type:** Academic practical project  
**Domain:** Data management and spreadsheet analytics  
**Platform:** Microsoft Excel  
**Dataset:** 40 book records, 8 attributes, 189 total copies

## Project overview

This project presents a structured approach to organising, retrieving, and analysing catalogue data in Microsoft Excel. A school-library catalogue is used as the practical scenario. The workbook contains 40 book records, each described by eight fields, and demonstrates sorting, filtering, criteria-based selection, aggregation, database functions, summary tables, and charts.

The purpose of this portfolio entry is to demonstrate practical data-handling and spreadsheet-analysis skills. The work is accurately described as spreadsheet-based data management; it is not presented as a SQL database or a relational database management system.

## Dataset structure

| Field | Data type | Purpose |
|---|---|---|
| Book ID | Numeric | Unique record identifier |
| Title | Text | Book title |
| Author | Text | Author name |
| Genre | Text | Classification |
| Publication year | Numeric | Publication metadata |
| Quantity | Numeric | Number of copies |
| Price | Numeric | Unit price in the sample dataset |
| Condition | Text | Item condition category |

The catalogue contains 40 records with unique IDs from 1001 to 1040. The total quantity is 189 copies. The values are educational sample data, not a live library inventory.

## Implemented operations

### Data organisation and retrieval
- Structured tabular dataset with consistent field headers
- Unique numeric identifiers for all records
- Multi-level sorting by genre and publication year
- AutoFilter examples using alternative (OR) and simultaneous (AND) conditions
- Selection of the lowest price values (six records are returned because the boundary value is shared)
- Filtering by item condition

### Criteria-based filtering
Advanced Filter examples cover:
- Inclusive publication-year range from 1900 to 2000
- Selection by a list of genres
- Formula-based selection combining publication year and price
- Quantity threshold of at least seven copies

### Aggregation and analysis
- Subtotals by genre
- Excel database functions: DSUM, DAVERAGE, DCOUNTA, and DMAX
- Pivot-table summaries by genre
- Cross-tabulation by genre and condition
- Charts for visual comparison

## Verified results

| Analysis | Result |
|---|---:|
| Catalogue records | 40 |
| Unique book IDs | 40 |
| Total copies | 189 |
| DSUM — copies in genre “Роман” | 29 |
| DAVERAGE — average quantity for condition “Новая” | 7 |
| DCOUNTA — records in genre “Фантастика” | 4 |
| DMAX — maximum quantity in genre “Приключения” | 8 |

Genre subtotals reconcile to 189 copies. Condition totals also reconcile to 189: New — 21; Satisfactory — 35; Good — 133.

## Skills demonstrated

- Spreadsheet-based data modelling and field definition
- Unique identifiers and record completeness checks
- Multi-key sorting and compound filtering
- Criteria-range construction for advanced selection
- Conditional calculations with Excel database functions
- Aggregation with subtotals and pivot tables
- Chart-based presentation and technical documentation

## Tools and implementation boundaries

**Tool:** Microsoft Excel.

This is a spreadsheet-based data-management exercise applying selected database concepts and Excel database functions to a structured range. It does not implement SQL queries, relational constraints, database normalisation, multi-user transactions, server-side storage, or application-level access control.

## Project files

The project package is intended to contain:

- `Library_Data_Management_Excel_Portfolio.xlsx` — reviewed Excel workbook
- `Library_Data_Management_Excel_Case_Study_Reviewed.docx` — English project report
- `Отчёт_по_управлению_и_анализу_данных_в_Excel.docx` — Russian project report

