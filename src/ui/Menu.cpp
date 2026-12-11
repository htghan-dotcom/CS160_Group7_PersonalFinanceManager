#include "ui/Menu.h"
#include "ui/DashboardView.h"
#include "Statistics.h"
#include "ConsoleUtils.h"
#include "Utils.h"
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

    void printSectionBanner(const std::string& title, const char* titleColor) {
        using namespace ConsoleUtils;
        std::cout << CYAN << "╭──────────────────────────────────────────────────────────────────────────────╮\n"
                  << "│ " << BOLD << titleColor << fitText(title, 76) << RESET << CYAN << " │\n"
                  << "╰──────────────────────────────────────────────────────────────────────────────╯\n" << RESET;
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
            std::cout << ConsoleUtils::RED << "[!] Invalid number. Please try again.\n" << ConsoleUtils::RESET;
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
            std::cout << ConsoleUtils::RED << "[!] Invalid date. Use DD/MM/YYYY.\n" << ConsoleUtils::RESET;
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

    int selectWallet(Wallet* wallets, int count, std::string& statusBanner, const std::string& headerTitle = "") {
        if (count == 0) {
            statusBanner = "[!] Please add a wallet first.";
            return -1;
        }
        ConsoleUtils::clearScreen();
        if (!headerTitle.empty()) {
            printSectionBanner(headerTitle, ConsoleUtils::CYAN);
        }
        DashboardView::renderDashboard(wallets, count);
        int id = static_cast<int>(readNumber("\nSelect Wallet ID: ", 1, 2147483647));
        if (findWalletIndexById(wallets, count, id) == -1) {
            statusBanner = "[!] Wallet ID not found.";
            return -1;
        }
        return id;
    }

    int selectSource(MasterDataManager& data, bool isIncome, std::string& statusBanner, const std::string& headerTitle = "") {
        ConsoleUtils::clearScreen();
        if (!headerTitle.empty()) {
            printSectionBanner(headerTitle, isIncome ? ConsoleUtils::GREEN : ConsoleUtils::RED);
        }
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
        int id = static_cast<int>(readNumber(isIncome ? "\nSelect Income Source ID: " : "\nSelect Expense Category ID: ", 1, 2147483647));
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
        using namespace ConsoleUtils;
        clearScreen();
        DashboardView::renderDashboard(wallets, count);

        std::cout << "\n" << CYAN
                  << "╭──────────────────────────────── WALLET ACTIONS ──────────────────────────────╮\n"
                  << "│  " << BOLD << GREEN << "[1]" << RESET << " Add New Wallet                  " << CYAN
                  << "│  " << RESET << BOLD << RED << "[3]" << RESET << " Delete Wallet                    " << CYAN << "│\n"
                  << "│  " << BOLD << "[2]" << RESET << " Rename Wallet                   " << CYAN
                  << "│  " << RESET << BOLD << YELLOW << "[0]" << RESET << " Back to Dashboard                " << CYAN << "│\n"
                  << "╰──────────────────────────────────────┴───────────────────────────────────────╯\n" << RESET;

        int choice = static_cast<int>(readNumber("Select an option (0-3): ", 0, 3));
        if (choice == 0 || std::cin.eof()) {
            return;
        }

        if (choice == 1) {
            int suggested = suggestNextWalletId(wallets, count);
            int id = static_cast<int>(readNumber("\nWallet ID (suggested " + std::to_string(suggested) + "): ", 1, 2147483647));
            if (findWalletIndexById(wallets, count, id) != -1) {
                statusBanner = "[!] Wallet ID already exists.";
                return;
            }
            std::string name = readText("Wallet name: ");
            name = nameNormallization(name);
            if (name.empty()) {
                statusBanner = "[!] Wallet name cannot be empty.";
                return;
            }
            long long balance = readNumber("Initial balance (VND): ", 0, MAX_AMOUNT);
            if (std::cin.eof()) {
                return;
            }
            addWallet(wallets, count, Wallet{id, name, balance});
            statusBanner = "[✓] Wallet \"" + name + "\" added.";
        } else if (choice == 2) {
            if (count == 0) {
                statusBanner = "[!] No wallets available to rename.";
                return;
            }
            int id = static_cast<int>(readNumber("\nWallet ID to rename: ", 1, 2147483647));
            std::string name = readText("New wallet name: ");
            name = nameNormallization(name);
            statusBanner = editWallet(wallets, count, id, name)
                ? "[✓] Wallet renamed successfully."
                : "[!] Wallet not found or name cannot be empty.";
        } else {
            if (count == 0) {
                statusBanner = "[!] No wallets available to delete.";
                return;
            }
            int id = static_cast<int>(readNumber("\nWallet ID to delete: ", 1, 2147483647));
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
        using namespace ConsoleUtils;
        clearScreen();
        data.displayIncomeSources();

        std::cout << "\n" << CYAN
                  << "╭─────────────────────────────────── ACTIONS ──────────────────────────────────╮\n"
                  << "│  " << BOLD << GREEN << "[1]" << RESET << " Add Source                      " << CYAN
                  << "│  " << RESET << BOLD << RED << "[3]" << RESET << " Delete Source                    " << CYAN << "│\n"
                  << "│  " << BOLD << "[2]" << RESET << " Rename Source                   " << CYAN
                  << "│  " << RESET << BOLD << YELLOW << "[0]" << RESET << " Back to Dashboard                " << CYAN << "│\n"
                  << "╰──────────────────────────────────────┴───────────────────────────────────────╯\n" << RESET;

        int choice = static_cast<int>(readNumber("Select an option (0-3): ", 0, 3));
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
                if (data.incomeCount == 0) {
                    std::cout << YELLOW << "[!] No income sources available to delete.\n" << RESET;
                    break;
                }
                int id = static_cast<int>(readNumber("\nEnter Income Source ID to delete: ", 1, 2147483647));
                if (isIncomeSourceInUse(id, incomes, incomeCount, recurring, recurringCount)) {
                    std::cout << RED << "[!] Cannot delete source: referenced by existing income or recurring schedules.\n" << RESET;
                } else {
                    std::cout << (data.deleteIncomeSource(id)
                        ? std::string(GREEN) + "[✓] Deleted income source successfully.\n" + RESET
                        : std::string(RED) + "[!] ID not found.\n" + RESET);
                }
                break;
            }
        }
        pauseScreen();
    }

    void expenseCategoriesMenu(MasterDataManager& data,
                               const ExpenseTransaction* expenses, int expenseCount,
                               const RecurringTransaction* recurring, int recurringCount) {
        using namespace ConsoleUtils;
        clearScreen();
        data.displayExpenseCategories();

        std::cout << "\n" << CYAN
                  << "╭─────────────────────────────────── ACTIONS ──────────────────────────────────╮\n"
                  << "│  " << BOLD << GREEN << "[1]" << RESET << " Add Category                    " << CYAN
                  << "│  " << RESET << BOLD << RED << "[3]" << RESET << " Delete Category                  " << CYAN << "│\n"
                  << "│  " << BOLD << "[2]" << RESET << " Rename Category                 " << CYAN
                  << "│  " << RESET << BOLD << YELLOW << "[0]" << RESET << " Back to Dashboard                " << CYAN << "│\n"
                  << "╰──────────────────────────────────────┴───────────────────────────────────────╯\n" << RESET;

        int choice = static_cast<int>(readNumber("Select an option (0-3): ", 0, 3));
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
                if (data.expenseCount == 0) {
                    std::cout << YELLOW << "[!] No expense categories available to delete.\n" << RESET;
                    break;
                }
                int id = static_cast<int>(readNumber("\nEnter Expense Category ID to delete: ", 1, 2147483647));
                if (isExpenseCategoryInUse(id, expenses, expenseCount, recurring, recurringCount)) {
                    std::cout << RED << "[!] Cannot delete category: referenced by existing expenses or recurring schedules.\n" << RESET;
                } else {
                    std::cout << (data.deleteExpenseCategory(id)
                        ? std::string(GREEN) + "[✓] Deleted expense category successfully.\n" + RESET
                        : std::string(RED) + "[!] ID not found.\n" + RESET);
                }
                break;
            }
        }
        pauseScreen();
    }

    void incomeMenu(MasterDataManager& data, Wallet* wallets, int walletCount,
                    IncomeTransaction*& list, int& count, int& capacity,
                    std::string& statusBanner) {
        using namespace ConsoleUtils;
        int walletId = selectWallet(wallets, walletCount, statusBanner,
                                    "  RECORD INCOME (+)  |  Step 1/3: Choose Destination Wallet");
        if (walletId == -1) {
            return;
        }
        int sourceId = selectSource(data, true, statusBanner,
                                    "  RECORD INCOME (+)  |  Step 2/3: Choose Income Source");
        if (sourceId == -1) {
            return;
        }

        clearScreen();
        printSectionBanner("  RECORD INCOME (+)  |  Step 3/3: Enter Transaction Details", GREEN);
        std::cout << DIM << "  Wallet : " << RESET << getWalletName(wallets, walletCount, walletId) << "\n"
                  << DIM << "  Source : " << RESET << getSourceName(data, sourceId, true) << "\n\n";

        long long amount = readNumber("Amount (VND): ", 1, MAX_AMOUNT);
        std::string today = currentDate();
        std::string dateText = readDate("Date (DD/MM/YYYY, Enter for " + today + "): ", false, true);
        std::string description = readText("Description (optional): ", true);
        if (std::cin.eof()) {
            return;
        }
        bool saved = recordIncome(list, count, capacity, dateText, sourceId,
                                  amount, walletId, description, wallets, walletCount);
        statusBanner = saved
            ? "[✓] Income +" + formatMoney(amount) + " recorded; wallet balance updated."
            : "[!] Cannot record income.";
    }

    void expenseMenu(MasterDataManager& data, Wallet* wallets, int walletCount,
                     ExpenseTransaction*& list, int& count, int& capacity,
                     std::string& statusBanner) {
        using namespace ConsoleUtils;
        int walletId = selectWallet(wallets, walletCount, statusBanner,
                                    "  RECORD EXPENSE (-)  |  Step 1/3: Choose Source Wallet");
        if (walletId == -1) {
            return;
        }
        int categoryId = selectSource(data, false, statusBanner,
                                      "  RECORD EXPENSE (-)  |  Step 2/3: Choose Expense Category");
        if (categoryId == -1) {
            return;
        }

        clearScreen();
        printSectionBanner("  RECORD EXPENSE (-)  |  Step 3/3: Enter Transaction Details", RED);
        std::cout << DIM << "  Wallet   : " << RESET << getWalletName(wallets, walletCount, walletId) << "\n"
                  << DIM << "  Category : " << RESET << getSourceName(data, categoryId, false) << "\n\n";

        long long amount = readNumber("Amount (VND): ", 1, MAX_AMOUNT);
        std::string today = currentDate();
        std::string dateText = readDate("Date (DD/MM/YYYY, Enter for " + today + "): ", false, true);
        std::string description = readText("Description (optional): ", true);
        if (std::cin.eof()) {
            return;
        }
        bool saved = recordExpense(list, count, capacity, dateText, categoryId,
                                   amount, walletId, description, wallets, walletCount);
        statusBanner = saved
            ? "[✓] Expense -" + formatMoney(amount) + " recorded; wallet balance updated."
            : "[!] Cannot record expense. Check wallet balance.";
    }

    void historyMenu(const MasterDataManager& data, const Wallet* wallets, int walletCount,
                     const IncomeTransaction* incomes, int incomeCount,
                     const ExpenseTransaction* expenses, int expenseCount) {
        using namespace ConsoleUtils;
        clearScreen();

        // Bảng lịch sử thu nhập (chuẩn 80 cột)
        std::cout << CYAN << "╭──────────────────────────────────────────────────────────────────────────────╮\n"
                  << "│ " << BOLD << GREEN << fitText("                         INCOME HISTORY (" + std::to_string(incomeCount) + " record(s))", 76) << RESET << CYAN << " │\n"
                  << "├────┬────────────┬──────────────┬────────────┬──────────────────┬─────────────┤\n"
                  << "│ " << RESET << BOLD << "ID" << RESET << CYAN
                  << " │ " << RESET << BOLD << "DATE      " << RESET << CYAN
                  << " │ " << RESET << BOLD << "SOURCE      " << RESET << CYAN
                  << " │ " << RESET << BOLD << "WALLET    " << RESET << CYAN
                  << " │ " << RESET << BOLD << "          AMOUNT" << RESET << CYAN
                  << " │ " << RESET << BOLD << "NOTE       " << RESET << CYAN << " │\n"
                  << "├────┼────────────┼──────────────┼────────────┼──────────────────┼─────────────┤\n" << RESET;

        if (incomeCount == 0) {
            std::cout << CYAN << "│ " << RESET << YELLOW
                      << fitText("No income transactions recorded yet.", 76)
                      << RESET << CYAN << " │\n" << RESET;
        } else {
            for (int i = 0; i < incomeCount; i++) {
                const IncomeTransaction& t = incomes[i];
                std::string amountText = "+" + formatMoney(t.amount);
                std::string noteText = t.description.empty() ? "-" : t.description;

                std::cout << CYAN << "│ " << RESET << fitText(std::to_string(t.id), 2)
                          << CYAN << " │ " << RESET << fitText(t.date, 10)
                          << CYAN << " │ " << RESET << fitText(getSourceName(data, t.sourceId, true), 12)
                          << CYAN << " │ " << RESET << fitText(getWalletName(wallets, walletCount, t.walletId), 10)
                          << CYAN << " │ " << RESET << GREEN << fitText(amountText, 16, true) << RESET
                          << CYAN << " │ " << RESET << fitText(noteText, 11)
                          << CYAN << " │\n" << RESET;
            }
        }
        std::cout << CYAN << "╰────┴────────────┴──────────────┴────────────┴──────────────────┴─────────────╯\n\n" << RESET;

        std::cout << CYAN << "╭──────────────────────────────────────────────────────────────────────────────╮\n"
                  << "│ " << BOLD << RED << fitText("                        EXPENSE HISTORY (" + std::to_string(expenseCount) + " record(s))", 76) << RESET << CYAN << " │\n"
                  << "├────┬────────────┬──────────────┬────────────┬──────────────────┬─────────────┤\n"
                  << "│ " << RESET << BOLD << "ID" << RESET << CYAN
                  << " │ " << RESET << BOLD << "DATE      " << RESET << CYAN
                  << " │ " << RESET << BOLD << "CATEGORY    " << RESET << CYAN
                  << " │ " << RESET << BOLD << "WALLET    " << RESET << CYAN
                  << " │ " << RESET << BOLD << "          AMOUNT" << RESET << CYAN
                  << " │ " << RESET << BOLD << "NOTE       " << RESET << CYAN << " │\n"
                  << "├────┼────────────┼──────────────┼────────────┼──────────────────┼─────────────┤\n" << RESET;

        if (expenseCount == 0) {
            std::cout << CYAN << "│ " << RESET << YELLOW
                      << fitText("No expense transactions recorded yet.", 76)
                      << RESET << CYAN << " │\n" << RESET;
        } else {
            for (int i = 0; i < expenseCount; i++) {
                const ExpenseTransaction& t = expenses[i];
                std::string amountText = "-" + formatMoney(t.amount);
                std::string noteText = t.description.empty() ? "-" : t.description;

                std::cout << CYAN << "│ " << RESET << fitText(std::to_string(t.id), 2)
                          << CYAN << " │ " << RESET << fitText(t.date, 10)
                          << CYAN << " │ " << RESET << fitText(getSourceName(data, t.categoryId, false), 12)
                          << CYAN << " │ " << RESET << fitText(getWalletName(wallets, walletCount, t.walletId), 10)
                          << CYAN << " │ " << RESET << RED << fitText(amountText, 16, true) << RESET
                          << CYAN << " │ " << RESET << fitText(noteText, 11)
                          << CYAN << " │\n" << RESET;
            }
        }
        std::cout << CYAN << "╰────┴────────────┴──────────────┴────────────┴──────────────────┴─────────────╯\n" << RESET;

        pauseScreen();
    }

    void statisticsMenu(MasterDataManager& data, Wallet* wallets, int walletCount,
                        const IncomeTransaction* incomes, int incomeCount,
                        const ExpenseTransaction* expenses, int expenseCount,
                        std::string& statusBanner) {
        using namespace ConsoleUtils;
        clearScreen();

        std::cout << CYAN
                  << "╭──────────────────────────── STATISTICS & REPORTS ────────────────────────────╮\n"
                  << "│  " << BOLD << "[1]" << RESET << " Date Range Overview           " << CYAN
                  << "│  " << RESET << BOLD << GREEN << "[4]" << RESET << " Annual Income Breakdown        " << CYAN << "│\n"
                  << "│  " << BOLD << "[2]" << RESET << " Wallet Date Range Overview    " << CYAN
                  << "│  " << RESET << BOLD << RED   << "[5]" << RESET << " Annual Expense Breakdown       " << CYAN << "│\n"
                  << "│  " << BOLD << "[3]" << RESET << " Annual Overview               " << CYAN
                  << "│  " << RESET << BOLD << YELLOW << "[0]" << RESET << " Back to Dashboard              " << CYAN << "│\n"
                  << "╰────────────────────────────────────┴─────────────────────────────────────────╯\n" << RESET;

        int choice = static_cast<int>(readNumber("Select an option (0-5): ", 0, 5));
        if (choice == 0 || std::cin.eof()) {
            return;
        }
        if (choice <= 2) {
            int walletId = -1;
            if (choice == 2) {
                walletId = selectWallet(wallets, walletCount, statusBanner, "  WALLET REPORT  |  Select Target Wallet");
                if (walletId == -1) {
                    return;
                }
            }
            std::string start = readDate("\nStart date (DD/MM/YYYY): ");
            std::string end = readDate("End date (DD/MM/YYYY): ");
            if (std::cin.eof()) {
                return;
            }
            if (choice == 1) {
                timeOverview(incomes, incomeCount, expenses, expenseCount, start, end);
            } else {
                Wallet* wallet = getWalletById(wallets, walletCount, walletId);
                if (wallet != nullptr) {
                    walletOverview(incomes, incomeCount, expenses, expenseCount, *wallet, start, end);
                }
            }
        } else {
            int count = static_cast<int>(readNumber("\nNumber of years to inspect: ", 1, 9999));
            for (int i = 0; i < count; i++) {
                int year = static_cast<int>(readNumber("Year (YYYY): ", 1, 9999));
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
        pauseScreen();
    }

    void recurringMenu(MasterDataManager& data, Wallet* wallets, int walletCount,
                       IncomeTransaction*& incomes, int& incomeCount, int& incomeCapacity,
                       ExpenseTransaction*& expenses, int& expenseCount, int& expenseCapacity,
                       RecurringTransaction*& list, int& count,
                       std::string& statusBanner) {
        using namespace ConsoleUtils;
        clearScreen();

        std::cout << CYAN
                  << "╭───────────────────────────── RECURRING SCHEDULES ────────────────────────────╮\n"
                  << "│  " << BOLD << GREEN << "[1]" << RESET << " Add Recurring Schedule        " << CYAN
                  << "│  " << RESET << BOLD << "[3]" << RESET << " Process Due Cycles Now         " << CYAN << "│\n"
                  << "│  " << BOLD << "[2]" << RESET << " View All Schedules (" << count << ")       " << CYAN
                  << "│  " << RESET << BOLD << YELLOW << "[0]" << RESET << " Back to Dashboard              " << CYAN << "│\n"
                  << "╰────────────────────────────────────┴─────────────────────────────────────────╯\n" << RESET;

        int choice = static_cast<int>(readNumber("Select an option (0-3): ", 0, 3));
        if (choice == 0 || std::cin.eof()) {
            return;
        }

        if (choice == 1) {
            bool isIncome = readNumber("\nSchedule Type (1 = Income, 2 = Expense): ", 1, 2) == 1;
            int walletId = selectWallet(wallets, walletCount, statusBanner,
                                        "  NEW RECURRING SCHEDULE  |  Step 1/3: Select Wallet");
            if (walletId == -1) {
                return;
            }
            int sourceId = selectSource(data, isIncome, statusBanner,
                                        "  NEW RECURRING SCHEDULE  |  Step 2/3: Select Source/Category");
            if (sourceId == -1) {
                return;
            }

            clearScreen();
            printSectionBanner("  NEW RECURRING SCHEDULE  |  Step 3/3: Schedule Parameters", CYAN);
            long long amount = readNumber("Amount (VND): ", 1, MAX_AMOUNT);
            std::string start = readDate("Start date (DD/MM/YYYY): ");
            std::string end = readDate("End date (Enter for indefinite): ", true);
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
            statusBanner = "[✓] Recurring schedule added. Use [8] -> [3] to process due cycles.";
        } else if (choice == 2) {
            clearScreen();
            std::cout << CYAN << "╭──────────────────────────────────────────────────────────────────────────────╮\n"
                      << "│ " << BOLD << fitText("                        ACTIVE RECURRING SCHEDULES", 76) << RESET << CYAN << " │\n"
                      << "├────┬─────────┬────────────┬──────────────┬──────────────────┬────────────────┤\n"
                      << "│ " << RESET << BOLD << "# " << RESET << CYAN
                      << " │ " << RESET << BOLD << "TYPE   " << RESET << CYAN
                      << " │ " << RESET << BOLD << "WALLET    " << RESET << CYAN
                      << " │ " << RESET << BOLD << "CATEGORY    " << RESET << CYAN
                      << " │ " << RESET << BOLD << "          AMOUNT" << RESET << CYAN
                      << " │ " << RESET << BOLD << "START DATE    " << RESET << CYAN << " │\n"
                      << "├────┼─────────┼────────────┼──────────────┼──────────────────┼────────────────┤\n" << RESET;

            if (count == 0) {
                std::cout << CYAN << "│ " << RESET << YELLOW
                          << fitText("No recurring schedules configured yet.", 76)
                          << RESET << CYAN << " │\n" << RESET;
            } else {
                for (int i = 0; i < count; i++) {
                    const RecurringTransaction& r = list[i];
                    const char* typeColor = r.isIncome ? GREEN : RED;
                    std::cout << CYAN << "│ " << RESET << fitText(std::to_string(i + 1), 2)
                              << CYAN << " │ " << RESET << typeColor << fitText(r.isIncome ? "Income" : "Expense", 7) << RESET
                              << CYAN << " │ " << RESET << fitText(getWalletName(wallets, walletCount, r.walletId), 10)
                              << CYAN << " │ " << RESET << fitText(getSourceName(data, r.sourceOrCategoryId, r.isIncome), 12)
                              << CYAN << " │ " << RESET << typeColor << fitText(formatMoney(r.amount), 16, true) << RESET
                              << CYAN << " │ " << RESET << fitText(r.startDate, 14)
                              << CYAN << " │\n" << RESET;
                }
            }
            std::cout << CYAN << "╰────┴─────────┴────────────┴──────────────┴──────────────────┴────────────────╯\n" << RESET;
            pauseScreen();
        } else if (choice == 3) {
            std::string today = currentDate();
            if (today.empty()) {
                statusBanner = "[!] Cannot read the current date.";
                return;
            }
            int added = processRecurringTransactions(list, count, today,
                incomes, incomeCount, incomeCapacity, expenses, expenseCount, expenseCapacity,
                wallets, walletCount);
            std::cout << "\n" << GREEN << "[✓] Processed on " << today << " | New transactions added: " << added << RESET
                      << "\n" << DIM << "Schedules not due, already processed, or lacking balance were skipped.\n" << RESET;
            pauseScreen();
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
    std::string statusBanner;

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
                  << "│  " << BOLD << "[1]" << RESET << " Manage Wallets                " << CYAN << "│  " << RESET << BOLD << GREEN << "[4]" << RESET << " Record Income (+)                  " << CYAN << "│\n"
                  << "│  " << BOLD << "[2]" << RESET << " Income Sources                " << CYAN << "│  " << RESET << BOLD << RED   << "[5]" << RESET << " Record Expense (-)                 " << CYAN << "│\n"
                  << "│  " << BOLD << "[3]" << RESET << " Expense Categories            " << CYAN << "│  " << RESET << BOLD << "[6]" << RESET << " Transaction History                " << CYAN << "│\n"
                  << "│  " << BOLD << "[7]" << RESET << " Statistics & Charts           " << CYAN << "│  " << RESET << BOLD << "[8]" << RESET << " Recurring Schedules                " << CYAN << "│\n"
                  << "│                                  " << CYAN << "  │  " << RESET << BOLD << YELLOW << "[0]" << RESET << " Exit Application                   " << CYAN << "│\n"
                  << "╰────────────────────────────────────┴─────────────────────────────────────────╯\n" << RESET;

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
    std::cout << YELLOW << "\nExiting application. Goodbye!\n" << RESET;
}