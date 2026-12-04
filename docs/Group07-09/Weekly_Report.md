# Weekly Report - Practical Week 09

* **Project:** Personal Finance Manager

* **Group ID:** Group07

* **Report Period:** 2026-11-28 to 2026-12-04

---

## 1. Summary of Weekly Activities

The team added binary save/load for all entities, with automatic loading on startup and saving on exit, fixed date handling in the statistics module, and polished the console interface and shared utilities. The `bugfixes` branch was merged into `main`. All features required by the project specification are now implemented.

---

## 2. Individual Member Reports

### Huỳnh Trần Gia Hân (`htghan-dotcom`)

* **Assigned Module:** Wallet Management & Data Persistence

* **Tasks Planned for the Week:**
    * Implement binary save/load and check balances after a restart.

* **Work Completed / Progress:**
    * Added sequential binary persistence for all entities and connected automatic loading on startup and saving on exit. Fixed a duplicate date check in the statistics module, updated the menu status banner now that data is kept after exiting, added binary files to `.gitignore` and merged the `bugfixes` branch into `main`.

* **Obstacles / Blockers:** None

* **Next Week Plan:** 
    * To be announced after the team decides on optional features and divides the remaining work.

---

### Nguyễn Gia Khánh (`gkhanhh-debug`)

* **Assigned Module:** Master Data & CLI Navigation Framework

* **Tasks Planned for the Week:**
    * Build from a fresh checkout and test invalid menu input.

* **Work Completed / Progress:**
    * Fixed bugs and synchronized the code, updated the CLI, corrected table alignment and polished the console interface. Merged the `bugfixes` branch with the remote changes.

* **Obstacles / Blockers:**
    * Console tables needed to be aligned to a consistent 80-column layout.

* **Next Week Plan:** 
    * To be announced after the team decides on optional features and divides the remaining work.

---

### Nguyễn Bá Đạt (`DatJust`)

* **Assigned Module:** Transaction Management & Shared Utilities

* **Tasks Planned for the Week:**
    * Test invalid IDs and expenses that exceed the wallet balance.

* **Work Completed / Progress:**
    * Added a new shared utility function and adjusted existing utility functions.

* **Obstacles / Blockers:** None

* **Next Week Plan:**
    * To be announced after the team decides on optional features and divides the remaining work.

---

### Nguyễn Đức Thành Đạt (`hiepsimauhong`)

* **Assigned Module:** Recurring Automation & Financial Statistics

* **Tasks Planned for the Week:**
    * Test month-end schedules and repeat the checks once save/load is available.
    * Review code

* **Work Completed / Progress:**
    * No commits by this member appear in the main branch history for this week because his tasks involved testing and reviewing, which were completed collaboratively with .team

* **Obs/ Blockers:**
    * Save/load was only completed at the end of the week, so duplicate checks for recurring schedules after a restart could not be repeated earlier.

* **Next Week Plan:**
    * To be announced after the team decides on optional features and divides the remaining work.

---

## 3. Sprint Retrospective & Overall Project Status

* **Repository Status:** The `bugfixes` branch was merged into `main`, including binary persistence, auto-load and auto-save, the statistics fix and the console interface updates.

* **Timeline Assessment:** All required features are complete. The team is now discussing optional features, reviewing and optimizing the code, and dividing the remaining submission deliverables: the Final Report, the Work Division document, the demo video with its YouTube link in `README.md`, and the final zip package without `build/` and temporary `.bin` files. Moving the `.bin` files into a `data/` folder is optional, since saving in the working directory already meets the binary file persistence requirement.