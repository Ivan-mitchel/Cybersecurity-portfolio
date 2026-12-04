# Library Data Management and Analysis in Microsoft Excel

**Project type:** Academic practical project  
**Domain:** Data management and spreadsheet analytics  
**Platform:** Microsoft Excel  
**Dataset:** 40 book records, 8 attributes, 189 total copies

## Overview

This project demonstrates a structured, spreadsheet-based approach to managing and analysing catalogue data. Using a school-library scenario, a dataset of 40 book records was organised around eight defined attributes and processed with Excel's sorting, filtering, database functions, subtotals, pivot tables, and charts.

The emphasis is on practical data operations: defining a consistent record structure, retrieving records under compound criteria, calculating grouped metrics, and presenting results.

## Dataset design

Each row represents one book record. The eight fields are:

| Field | Data type | Purpose |
|---|---|---|
| Book ID | Numeric | Unique record identifier |
| Title | Text | Book title |
| Author | Text | Author name |
| Genre | Text | Classification |
| Publication year | Numeric | Publication metadata |
| Quantity | Numeric | Number of copies |
| Price | Numeric | Example unit price |
| Condition | Text | Item condition category |

The source dataset contains 40 records with unique IDs from 1001 to 1040. The workbook includes supporting sheets for field descriptions, instructions, sorting, filtering, criteria, subtotals, and summary analysis. The values are educational sample data, not a live library inventory.

## Implemented capabilities

### Data organisation and retrieval
- Structured tabular dataset with consistent field headers
- Unique numeric identifiers for all 40 records
- Multi-level sorting by genre and publication year
- AutoFilter examples using OR and AND logic
- Top-N filtering for the five lowest price values (ties at the boundary can return more than five records)
- Filtering by item condition

### Criteria-based querying
Advanced Filter criteria demonstrate:
- Inclusive publication-year range (1900–2000)
- Selection by a list of genres
- Formula-based selection combining publication year and price
- Quantity threshold of at least seven copies

### Aggregation and analysis
- Subtotals by genre
- Database functions: DSUM, DAVERAGE, DCOUNTA, and DMAX
- Pivot-table summaries by genre
- Cross-tabulation by genre and condition
- Charts for visual comparison

## Verified results

The workbook was inspected programmatically. The main catalogue contains 40 populated records, 40 unique IDs, eight populated attributes per record, and 189 total copies.

| Analysis | Verified result |
|---|---:|
| Total catalogue records | 40 |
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

This is a spreadsheet-based data-management exercise. It applies selected database concepts and Excel database functions to a structured range. It does **not** implement a SQL database or relational DBMS: the work does not include SQL queries, relational constraints, database normalisation, multi-user transactions, server-side storage, or application-level access control.

## Deliverables

The reviewed portfolio workbook and the detailed case-study document are being prepared for public release alongside this project description.

## Data note

The catalogue is educational sample data. Its prices, quantities, and condition values must not be interpreted as a real institution's inventory.
