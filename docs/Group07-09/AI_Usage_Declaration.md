# AI Usage Declaration - Practical Week 09

- **Project:** Personal Finance Manager
- **Group ID:** Group07
- **Report Period:** 2026-11-28 to 2026-12-04

## 1. Team Summary Overview

| Full Name | GitHub Username | AI Model | Status / Declaration |
| :--- | :--- | :--- | :--- |
| Huỳnh Trần Gia Hân | `htghan-dotcom` | None | Did not use AI during this period. |
| Nguyễn Bá Đạt | `DatJust` | None | Did not use AI during this period. |
| Nguyễn Đức Thành Đạt | `hiepsimauhong` | None | Did not use AI during this period. |
| Nguyễn Gia Khánh | `gkhanhh-debug` | Gemini | Used AI as an assisting tool for console UI formatting, UTF-8 configuration, and test support (see Section 2.4). |

## 2. Individual Declarations

### 2.1. Huỳnh Trần Gia Hân
- **Assigned Module:** Wallet Management & Data Persistence
- **Declaration:** Did not use AI during this period.

### 2.2. Nguyễn Bá Đạt
- **Assigned Module:** Transaction Management & Shared Utilities
- **Declaration:** Did not use AI during this period.

### 2.3. Nguyễn Đức Thành Đạt
- **Assigned Module:** Recurring Automation & Financial Statistics
- **Declaration:** Did not use AI during this period.

### 2.4. Nguyễn Gia Khánh
- **Assigned Module:** Master Data & CLI Navigation Framework
- **Model:** Gemini
- **Declaration:** During the development of CS160 - Group 07 - Personal Finance Manager, Google Gemini was used as an assisting tool strictly for UI formatting, encoding configuration, and testing support:
  - **Console UI Standardization & UTF-8 Configuration:** Assisted in aligning ASCII/Unicode box-drawing tables to an 80-column console layout (`ConsoleUtils.h`, `Menu.cpp`, `Statistics.cpp`) and adding UTF-8 compiler flags in `CMakeLists.txt` for Windows terminals.
  - **Test Input Generation:** Generated sample console input sequences (stdin) to populate wallets, income sources, expense categories, and transactions for presentation demos.
  - **Test Case Design:** Suggested functional and edge-case testing scenarios (overdraft prevention, referential integrity checks on deletion, recurring cycle deduplication, and date range validation).

  All core data structures (manual dynamic arrays without STL containers), memory management, and business logic were designed, implemented, and verified by the project team.