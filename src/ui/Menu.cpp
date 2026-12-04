#include "ui/Menu.h"
#include "ui/DashboardView.h"
#include "Statistics.h"
#include "ConsoleUtils.h"
#include <ctime>
#include <limits>

namespace {
    constexpr long long MAX_AMOUNT = 1000000000000000LL;

    bool isWalletInUse(int walletId,
                       const IncomeTransaction* incomes, int incomeCount,
                       const ExpenseTransaction* expenses, int expenseCount,
                       const RecurringTransaction* recurring, int recurringCount) {
        for (int i = 0; i < incomeCount; i++) {
            if (incomes[i].walletId == walletId) {
                return true;
            }
        }
        for (int i = 0; i < expenseCount; i++) {
            if (expenses[i].walletId == walletId) {
                return true;
            }
        }
        for (int i = 0; i < recurringCount; i++) {
            if (recurring[i].walletId == walletId) {
                return true;
            }
        }
        return false;
    }

    bool isIncomeSourceInUse(int sourceId, const IncomeTransaction* incomes, int incomeCount,
                             const RecurringTransaction* recurring, int recurringCount) {
        for (int i = 0; i < incomeCount; i++) {
            if (incomes[i].sourceId == sourceId) {
                return true;
            }
        }
        for (int i = 0; i < recurringCount; i++) {
            if (recurring[i].isIncome && recurring[i].sourceOrCategoryId == sourceId) {
                return true;
            }
        }
        return false;
    }

    bool isExpenseCategoryInUse(int categoryId, const ExpenseTransaction* expenses, int expenseCount,
                                const RecurringTransaction* recurring, int recurringCount) {
        for (int i = 0; i < expenseCount; i++) {
            if (expenses[i].categoryId == categoryId) {
                return true;
            }
        }
        for (int i = 0; i < recurringCount; i++) {
            if (!recurring[i].isIncome && recurring[i].sourceOrCategoryId == categoryId) {
                return true;
            }
        }
        return false;
    }

    long long readNumber(const std::string& prompt, long long minimum, long long maximum) {
        long long value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                if (value >= minimum && value <= maximum) {
                    return value;
                }
            } else {
                if (std::cin.eof()) {
                    return minimum;
                }
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            std::cout << ConsoleUtils::RED << "Invalid number. Please try again.\n" << ConsoleUtils::RESET;
        }
    }

    std::string readText(const std::string& prompt, bool allowEmpty = false) {
        std::string text;
        do {
            std::cout << prompt;
            if (!std::getline(std::cin, text)) {
                return "";
            }
        } while (!allowEmpty && text.find_first_not_of(" \t\r") == std::string::npos);
        return text;
    }

    std::string currentDate() {
        std::time_t now = std::time(nullptr);
        std::tm* today = std::localtime(&now);
        char text[11]{};
        if (today != nullptr) {
            std::strftime(text, sizeof(text), "%d/%m/%Y", today);
        }
        return text;
    }

    std::string readDate(const std::string& prompt, bool allowEmpty = false, bool allowTodayDefault = false) {
        while (true) {
            std::string text = readText(prompt, allowEmpty || allowTodayDefault);
            if (std::cin.eof()) {
                return text;
            }
            if (text.empty()) {
                if (allowTodayDefault) {
                    return currentDate();
                }
                if (allowEmpty) {
                    return text;
                }
            }
            date d{};
            if (parsingDate(text, d) && dateValid(d) && d.year >= 1) {
                return text;
            }
            std::cout << ConsoleUtils::RED << "Invalid date. Use DD/MM/YYYY.\n" << ConsoleUtils::RESET;
        }
    }

    int suggestNextWalletId(const Wallet* wallets, int count) {
        int maxId = 0;
        for (int i = 0; i < count; ++i) {
            if (wallets[i].id > maxId) {
                maxId = wallets[i].id;
            }
        }
        return maxId + 1;
    }

    int selectWallet(Wallet* wallets, int count, std::string& statusBanner) {
        if (count == 0) {
            statusBanner = "[!] Please add a wallet first.";
            return -1;
        }
        DashboardView::renderDashboard(wallets, count);
        int id = static_cast<int>(readNumber("Wallet ID: ", 1, 2147483647));
        if (findWalletIndexById(wallets, count, id) == -1) {
            statusBanner = "[!] Wallet ID not found.";
            return -1;
        }
        return id;
    }

    int selectSource(MasterDataManager& data, bool isIncome, std::string& statusBanner) {
        if (isIncome) {
            data.displayIncomeSources();
        } else {
            data.displayExpenseCategories();
        }
        if ((isIncome ? data.incomeCount : data.expenseCount) == 0) {
            statusBanner = isIncome ? "[!] Please add an income source first."
                                    : "[!] Please add an expense category first.";
            return -1;
        }
        int id = static_cast<int>(readNumber(isIncome ? "Source ID: " : "Category ID: ", 1, 2147483647));
        bool exists = isIncome ? data.isIncomeSourceIdExists(id) : data.isExpenseCategoryExists(id);
        if (!exists) {
            statusBanner = "[!] Source/Category ID not found.";
            return -1;
        }
        return id;
    }

    std::string getWalletName(const Wallet* wallets, int count, int id) {
        int index = findWalletIndexById(wallets, count, id);
        return index == -1 ? "Unknown" : wallets[index].name;
    }

    std::string getSourceName(const MasterDataManager& data, int id, bool isIncome) {
        if (isIncome) {
            for (int i = 0; i < data.incomeCount; i++) {
                if (data.incomeSources[i].sourceID == id) {
                    return data.incomeSources[i].sourceName;
                }
            }
        } else {
            for (int i = 0; i < data.expenseCount; i++) {
                if (data.expenseCategories[i].categoryID == id) {
                    return data.expenseCategories[i].categoryName;
                }
            }
        }
        return "Unknown";
    }

    void walletMenu(Wallet*& wallets, int& count,
                    const IncomeTransaction* incomes, int incomeCount,
                    const ExpenseTransaction* expenses, int expenseCount,
                    const RecurringTransaction* recurring, int recurringCount,
                    std::string& statusBanner) {
        DashboardView::renderDashboard(wallets, count);
        int choice = static_cast<int>(readNumber("1. Add wallet\n2. Rename wallet\n3. Delete wallet\n0. Back\nChoice: ", 0, 3));
        if (choice == 0) {
            return;
        }

        if (choice == 1) {
            int suggested = suggestNextWalletId(wallets, count);
            int id = static_cast<int>(readNumber("Wallet ID (suggested " + std::to_string(suggested) + "): ", 1, 2147483647));
            if (findWalletIndexById(wallets, count, id) != -1) {
                statusBanner = "[!] Wallet ID already exists.";
                return;
            }
            std::string name = readText("Wallet name: ");
            long long balance = readNumber("Initial balance: ", 0, MAX_AMOUNT);
            if (std::cin.eof()) {
                return;
            }
            addWallet(wallets, count, Wallet{id, name, balance});
            statusBanner = "[✓] Wallet \"" + name + "\" added.";
        } else if (choice == 2) {
            int id = static_cast<int>(readNumber("Wallet ID: ", 1, 2147483647));
            std::string name = readText("New name: ");
            statusBanner = editWallet(wallets, count, id, name)
                ? "[✓] Wallet renamed successfully."
                : "[!] Wallet not found.";
        } else {
            int id = static_cast<int>(readNumber("Wallet ID: ", 1, 2147483647));
            if (isWalletInUse(id, incomes, incomeCount, expenses, expenseCount, recurring, recurringCount)) {
                statusBanner = "[!] Cannot delete wallet: referenced by existing transactions/schedules.";
                return;
            }
            statusBanner = deleteWallet(wallets, count, id)
                ? "[✓] Wallet deleted."
                : "[!] Wallet not found.";
        }
    }

    void incomeSourcesMenu(MasterDataManager& data,
                           const IncomeTransaction* incomes, int incomeCount,
                           const RecurringTransaction* recurring, int recurringCount) {
        data.displayIncomeSources();
        int choice = static_cast<int>(readNumber("1. Add source\n2. Rename source\n3. Delete source\n0. Back\nChoice: ", 0, 3));
        if (choice == 0 || std::cin.eof()) {
            return;
        }
        switch (choice) {
            case 1:
                data.addIncomeSource();
                break;
            case 2:
                data.updateIncomeSource();
                break;
            case 3: {
                int id = static_cast<int>(readNumber("Enter Income Source ID to delete: ", 1, 2147483647));
                if (isIncomeSourceInUse(id, incomes, incomeCount, recurring, recurringCount)) {
                    std::cout << ConsoleUtils::RED << "Cannot delete source: it is referenced by existing income or recurring schedules.\n" << ConsoleUtils::RESET;
                } else {
                    std::cout << (data.deleteIncomeSource(id)
                        ? std::string(ConsoleUtils::GREEN) + "Deleted Income Source Successfully!\n" + ConsoleUtils::RESET
                        : std::string(ConsoleUtils::RED) + "ID not found!\n" + ConsoleUtils::RESET);
                }
                break;
            }
        }
        ConsoleUtils::pauseScreen();
    }

    void expenseCategoriesMenu(MasterDataManager& data,
                               const ExpenseTransaction* expenses, int expenseCount,
                               const RecurringTransaction* recurring, int recurringCount) {
        data.displayExpenseCategories();
        int choice = static_cast<int>(readNumber("1. Add category\n2. Rename category\n3. Delete category\n0. Back\nChoice: ", 0, 3));
        if (choice == 0 || std::cin.eof()) {
            return;
        }
        switch (choice) {
            case 1:
                data.addExpenseCategory();
                break;
            case 2:
                data.updateExpenseCategory();
                break;
            case 3: {
                int id = static_cast<int>(readNumber("Enter Expense Category ID to delete: ", 1, 2147483647));
                if (isExpenseCategoryInUse(id, expenses, expenseCount, recurring, recurringCount)) {
                    std::cout << ConsoleUtils::RED << "Cannot delete category: it is referenced by existing expenses or recurring schedules.\n" << ConsoleUtils::RESET;
                } else {
                    std::cout << (data.deleteExpenseCategory(id)
                        ? std::string(ConsoleUtils::GREEN) + "Deleted Expense Category Successfully!\n" + ConsoleUtils::RESET
                        : std::string(ConsoleUtils::RED) + "ID not found!\n" + ConsoleUtils::RESET);
                }
                break;
            }
        }
        ConsoleUtils::pauseScreen();
    }

    void incomeMenu(MasterDataManager& data, Wallet* wallets, int walletCount,
                    IncomeTransaction*& list, int& count, int& capacity,
                    std::string& statusBanner) {
        int walletId = selectWallet(wallets, walletCount, statusBanner);
        if (walletId == -1) {
            return;
        }
        int sourceId = selectSource(data, true, statusBanner);
        if (sourceId == -1) {
            return;
        }
        long long amount = readNumber("Amount: ", 1, MAX_AMOUNT);
        std::string today = currentDate();
        std::string dateText = readDate("Date (DD/MM/YYYY, Enter for " + today + "): ", false, true);
        std::string description = readText("Description (optional): ", true);
        if (std::cin.eof()) {
            return;
        }
        bool saved = recordIncome(list, count, capacity, dateText, sourceId,
                                  amount, walletId, description, wallets, walletCount);
        statusBanner = saved
            ? "[✓] Income +" + ConsoleUtils::formatMoney(amount) + " recorded; wallet balance updated."
            : "[!] Cannot record income.";
    }

    void expenseMenu(MasterDataManager& data, Wallet* wallets, int walletCount,
                     ExpenseTransaction*& list, int& count, int& capacity,
                     std::string& statusBanner) {
        int walletId = selectWallet(wallets, walletCount, statusBanner);
        if (walletId == -1) {
            return;
        }
        int categoryId = selectSource(data, false, statusBanner);
        if (categoryId == -1) {
            return;
        }
        long long amount = readNumber("Amount: ", 1, MAX_AMOUNT);
        std::string today = currentDate();
        std::string dateText = readDate("Date (DD/MM/YYYY, Enter for " + today + "): ", false, true);
        std::string description = readText("Description (optional): ", true);
        if (std::cin.eof()) {
            return;
        }
        bool saved = recordExpense(list, count, capacity, dateText, categoryId,
                                   amount, walletId, description, wallets, walletCount);
        statusBanner = saved
            ? "[✓] Expense -" + ConsoleUtils::formatMoney(amount) + " recorded; wallet balance updated."
            : "[!] Cannot record expense. Check wallet balance.";
    }

    void historyMenu(const MasterDataManager& data, const Wallet* wallets, int walletCount,
                     const IncomeTransaction* incomes, int incomeCount,
                     const ExpenseTransaction* expenses, int expenseCount) {
        using namespace ConsoleUtils;
        clearScreen();

        // Bảng lịch sử thu nhập
        std::cout << BOLD << GREEN << "╭────────────────────────────────────── INCOME HISTORY ───────────────────────────────────────╮\n" << RESET
                  << DIM << "├──────┬────────────┬─────────────────┬────────────────┬───────────────────┬──────────────────┤\n"
                  << "│ " << RESET << BOLD << "ID  " << RESET << DIM
                  << " │ " << RESET << BOLD << "DATE      " << RESET << DIM
                  << " │ " << RESET << BOLD << "SOURCE         " << RESET << DIM
                  << " │ " << RESET << BOLD << "WALLET        " << RESET << DIM
                  << " │ " << RESET << BOLD << "           AMOUNT" << RESET << DIM
                  << " │ " << RESET << BOLD << "NOTE            " << RESET << DIM << " │\n"
                  << "├──────┼────────────┼─────────────────┼────────────────┼───────────────────┼──────────────────┤\n" << RESET;

        if (incomeCount == 0) {
            std::cout << DIM << "│ " << RESET << YELLOW
                      << fitText("No income transactions recorded yet.", 91)
                      << RESET << DIM << " │\n" << RESET;
        } else {
            for (int i = 0; i < incomeCount; i++) {
                const IncomeTransaction& t = incomes[i];
                std::string amountText = "+" + formatMoney(t.amount);
                std::string noteText = t.description.empty() ? "-" : t.description;

                std::cout << DIM << "│ " << RESET << fitText(std::to_string(t.id), 4)
                          << DIM << " │ " << RESET << fitText(t.date, 10)
                          << DIM << " │ " << RESET << fitText(getSourceName(data, t.sourceId, true), 15)
                          << DIM << " │ " << RESET << fitText(getWalletName(wallets, walletCount, t.walletId), 14)
                          << DIM << " │ " << RESET << GREEN << fitText(amountText, 17, true) << RESET
                          << DIM << " │ " << RESET << fitText(noteText, 16)
                          << DIM << " │\n" << RESET;
            }
        }
        std::cout << DIM << "╰──────┴────────────┴─────────────────┴────────────────┴───────────────────┴──────────────────╯\n\n" << RESET;

        // Bảng lịch sử chi tiêu
        std::cout << BOLD << RED << "╭────────────────────────────────────── EXPENSE HISTORY ──────────────────────────────────────╮\n" << RESET
                  << DIM << "├──────┬────────────┬─────────────────┬────────────────┬───────────────────┬──────────────────┤\n"
                  << "│ " << RESET << BOLD << "ID  " << RESET << DIM
                  << " │ " << RESET << BOLD << "DATE      " << RESET << DIM
                  << " │ " << RESET << BOLD << "CATEGORY       " << RESET << DIM
                  << " │ " << RESET << BOLD << "WALLET        " << RESET << DIM
                  << " │ " << RESET << BOLD << "           AMOUNT" << RESET << DIM
                  << " │ " << RESET << BOLD << "NOTE            " << RESET << DIM << " │\n"
                  << "├──────┼────────────┼─────────────────┼────────────────┼───────────────────┼──────────────────┤\n" << RESET;

        if (expenseCount == 0) {
            std::cout << DIM << "│ " << RESET << YELLOW
                      << fitText("No expense transactions recorded yet.", 91)
                      << RESET << DIM << " │\n" << RESET;
        } else {
            for (int i = 0; i < expenseCount; i++) {
                const ExpenseTransaction& t = expenses[i];
                std::string amountText = "-" + formatMoney(t.amount);
                std::string noteText = t.description.empty() ? "-" : t.description;

                std::cout << DIM << "│ " << RESET << fitText(std::to_string(t.id), 4)
                          << DIM << " │ " << RESET << fitText(t.date, 10)
                          << DIM << " │ " << RESET << fitText(getSourceName(data, t.categoryId, false), 15)
                          << DIM << " │ " << RESET << fitText(getWalletName(wallets, walletCount, t.walletId), 14)
                          << DIM << " │ " << RESET << RED << fitText(amountText, 17, true) << RESET
                          << DIM << " │ " << RESET << fitText(noteText, 16)
                          << DIM << " │\n" << RESET;
            }
        }
        std::cout << DIM << "╰──────┴────────────┴─────────────────┴────────────────┴───────────────────┴──────────────────╯\n" << RESET;

        pauseScreen();
    }

    void statisticsMenu(MasterDataManager& data, Wallet* wallets, int walletCount,
                        const IncomeTransaction* incomes, int incomeCount,
                        const ExpenseTransaction* expenses, int expenseCount,
                        std::string& statusBanner) {
        int choice = static_cast<int>(readNumber(
            "1. Date range overview\n2. Wallet/date range overview\n3. Annual overview\n"
            "4. Annual income breakdown\n5. Annual expense breakdown\n0. Back\nChoice: ", 0, 5));
        if (choice == 0) {
            return;
        }
        if (choice <= 2) {
            int walletId = -1;
            if (choice == 2) {
                walletId = selectWallet(wallets, walletCount, statusBanner);
                if (walletId == -1) {
                    return;
                }
            }
            std::string start = readDate("Start date (DD/MM/YYYY): ");
            std::string end = readDate("End date (DD/MM/YYYY): ");
            if (std::cin.eof()) {
                return;
            }
            if (choice == 1) {
                timeOverview(incomes, incomeCount, expenses, expenseCount, start, end);
            } else {
                Wallet* wallet = getWalletById(wallets, walletCount, walletId);
                walletOverview(incomes, incomeCount, expenses, expenseCount, *wallet, start, end);
            }
        } else {
            int count = static_cast<int>(readNumber("Number of years: ", 1, 9999));
            for (int i = 0; i < count; i++) {
                int year = static_cast<int>(readNumber("Year: ", 1, 9999));
                if (std::cin.eof()) {
                    return;
                }
                if (choice == 3) {
                    annualOverview(incomes, incomeCount, expenses, expenseCount, year);
                } else if (choice == 4) {
                    annualIncomeBreakdown(incomes, incomeCount, data.incomeSources, data.incomeCount, year);
                } else {
                    annualExpenseBreakdown(expenses, expenseCount, data.expenseCategories, data.expenseCount, year);
                }
            }
        }
        ConsoleUtils::pauseScreen();
    }

    void recurringMenu(MasterDataManager& data, Wallet* wallets, int walletCount,
                       IncomeTransaction*& incomes, int& incomeCount, int& incomeCapacity,
                       ExpenseTransaction*& expenses, int& expenseCount, int& expenseCapacity,
                       RecurringTransaction*& list, int& count,
                       std::string& statusBanner) {
        int choice = static_cast<int>(readNumber("1. Add schedule\n2. View schedules\n3. Check current cycle\n0. Back\nChoice: ", 0, 3));
        if (choice == 1) {
            bool isIncome = readNumber("1. Income\n2. Expense\nType: ", 1, 2) == 1;
            int walletId = selectWallet(wallets, walletCount, statusBanner);
            if (walletId == -1) {
                return;
            }
            int sourceId = selectSource(data, isIncome, statusBanner);
            if (sourceId == -1) {
                return;
            }
            long long amount = readNumber("Amount: ", 1, MAX_AMOUNT);
            std::string start = readDate("Start date (DD/MM/YYYY): ");
            std::string end = readDate("End date (blank for indefinite): ", true);
            date a{}, b{};
            if (!end.empty() && parsingDate(start, a) && parsingDate(end, b) && cmpDate(a, b) > 0) {
                statusBanner = "[!] End date must not precede start date.";
                return;
            }
            std::string description = readText("Description (optional): ", true);
            if (std::cin.eof()) {
                return;
            }
            RecurringTransaction* next = new RecurringTransaction[count + 1];
            for (int i = 0; i < count; i++) {
                next[i] = list[i];
            }
            next[count] = {isIncome, walletId, sourceId, amount, description, start, end, 0};
            delete[] list;
            list = next;
            count++;
            statusBanner = "[✓] Schedule added. Use [8] -> [3] Check current cycle to process it.";
        } else if (choice == 2) {
            if (count == 0) {
                std::cout << ConsoleUtils::YELLOW << "No recurring schedules.\n" << ConsoleUtils::RESET;
            }
            for (int i = 0; i < count; i++) {
                const RecurringTransaction& r = list[i];
                const char* typeColor = r.isIncome ? ConsoleUtils::GREEN : ConsoleUtils::RED;
                std::cout << i + 1 << " | " << typeColor << (r.isIncome ? "Income" : "Expense") << ConsoleUtils::RESET
                          << " | " << getWalletName(wallets, walletCount, r.walletId)
                          << " | " << getSourceName(data, r.sourceOrCategoryId, r.isIncome)
                          << " | " << typeColor << ConsoleUtils::formatMoney(r.amount) << ConsoleUtils::RESET
                          << " | " << r.startDate << " - "
                          << (r.endDate.empty() ? "Indefinite" : r.endDate)
                          << " | Last cycle: " << r.lastCreatedCycle << '\n';
            }
            ConsoleUtils::pauseScreen();
        } else if (choice == 3) {
            std::string today = currentDate();
            if (today.empty()) {
                statusBanner = "[!] Cannot read the current date.";
                return;
            }
            int added = processRecurringTransactions(list, count, today,
                incomes, incomeCount, incomeCapacity, expenses, expenseCount, expenseCapacity,
                wallets, walletCount);
            std::cout << ConsoleUtils::CYAN << "Date: " << today << " | Transactions added: " << added << ConsoleUtils::RESET
                      << "\nSchedules not due, already processed or unsuccessful were skipped.\n";
            ConsoleUtils::pauseScreen();
        }
    }
}

void MenuSystem::runMainLoop(
    MasterDataManager& masterManager, Wallet*& wallets, int& walletCount,
    IncomeTransaction*& incomeList, int& incomeCount, int& incomeCapacity,
    ExpenseTransaction*& expenseList, int& expenseCount, int& expenseCapacity,
    RecurringTransaction*& recurringList, int& recurringCount
) {
    using namespace ConsoleUtils;
    std::string today = currentDate();
    std::string statusBanner = "Session mode: data is kept until you exit.";

    if (!today.empty()) {
        int autoAdded = processRecurringTransactions(recurringList, recurringCount, today,
            incomeList, incomeCount, incomeCapacity, expenseList, expenseCount, expenseCapacity,
            wallets, walletCount);
        if (autoAdded > 0) {
            statusBanner = "[✓] Auto-processed " + std::to_string(autoAdded) + " recurring transaction(s) for " + today + ".";
        }
    }

    while (!std::cin.eof()) {
        clearScreen();
        DashboardView::renderDashboard(wallets, walletCount, statusBanner);
        statusBanner.clear();

        std::cout << "\n" << CYAN
                  << "╭────────────────────────────────── MAIN MENU ─────────────────────────────────╮\n"
                  << "│  " << BOLD << "[1]" << RESET << " Manage Wallets                " << CYAN << "│  " << RESET << BOLD << GREEN << "[4]" << RESET << " Record Income (+)             " << CYAN << "│\n"
                  << "│  " << BOLD << "[2]" << RESET << " Income Sources                " << CYAN << "│  " << RESET << BOLD << RED   << "[5]" << RESET << " Record Expense (-)            " << CYAN << "│\n"
                  << "│  " << BOLD << "[3]" << RESET << " Expense Categories            " << CYAN << "│  " << RESET << BOLD << "[6]" << RESET << " Transaction History           " << CYAN << "│\n"
                  << "│  " << BOLD << "[7]" << RESET << " Statistics & Charts           " << CYAN << "│  " << RESET << BOLD << "[8]" << RESET << " Recurring Schedules           " << CYAN << "│\n"
                  << "│                                  " << CYAN << " │  " << RESET << BOLD << YELLOW << "[0]" << RESET << " Exit Application              " << CYAN << "│\n"
                  << "╰──────────────────────────────────────────────────────────────────────────────╯\n" << RESET;

        int choice = static_cast<int>(readNumber("Select an option (0-8): ", 0, 8));
        if (choice == 0 || std::cin.eof()) {
            break;
        }
        switch (choice) {
            case 1:
                walletMenu(wallets, walletCount, incomeList, incomeCount, expenseList, expenseCount, recurringList, recurringCount, statusBanner);
                break;
            case 2:
                incomeSourcesMenu(masterManager, incomeList, incomeCount, recurringList, recurringCount);
                break;
            case 3:
                expenseCategoriesMenu(masterManager, expenseList, expenseCount, recurringList, recurringCount);
                break;
            case 4:
                incomeMenu(masterManager, wallets, walletCount, incomeList, incomeCount, incomeCapacity, statusBanner);
                break;
            case 5:
                expenseMenu(masterManager, wallets, walletCount, expenseList, expenseCount, expenseCapacity, statusBanner);
                break;
            case 6:
                historyMenu(masterManager, wallets, walletCount, incomeList, incomeCount, expenseList, expenseCount);
                break;
            case 7:
                statisticsMenu(masterManager, wallets, walletCount, incomeList, incomeCount, expenseList, expenseCount, statusBanner);
                break;
            case 8:
                recurringMenu(masterManager, wallets, walletCount,
                    incomeList, incomeCount, incomeCapacity, expenseList, expenseCount, expenseCapacity,
                    recurringList, recurringCount, statusBanner);
                break;
        }
    }
    std::cout << YELLOW << "\nExiting application. Session data cleared.\n" << RESET;
}