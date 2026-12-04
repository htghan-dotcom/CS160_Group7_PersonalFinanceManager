#include "Statistics.h"
#include "ConsoleUtils.h"
#include <iostream>
#include <iomanip>

long long totalIncomeRange(
    const IncomeTransaction* incomeList,
    int incomeCount,
    const std::string& dateStart,
    const std::string& dateEnd,
    int walletId,
    int sourceId
) {
    if(incomeList == nullptr && incomeCount != 0){
        std::cout << ConsoleUtils::RED << "[!] Invalid income list.\n" << ConsoleUtils::RESET;
        return -1;
    }

    std::string normalizedStart = dateStart;
    std::string normalizedEnd = dateEnd;
    date start{}, end{};
    if(!parsingDate(dateStart, start) ||
        !parsingDate(dateEnd, end) || !dateValid(start) || !dateValid(end)){
        std::cout << ConsoleUtils::RED << "[!] Invalid start or end date.\n" << ConsoleUtils::RESET;
    if(!parsingDate(normalizedStart, start) ||
        !parsingDate(normalizedEnd, end) || !dateValid(start) || !dateValid(end)){
        std::cout << "Invalid start or end date.\n";
        return -1;
    }
    if(cmpDate(start, end) > 0){
        std::cout << ConsoleUtils::RED << "[!] Invalid date range.\n" << ConsoleUtils::RESET;
        return -1;
    }

    long long total = 0;
    for (int i = 0; i < incomeCount; i++) {
        const IncomeTransaction& data = incomeList[i];

        bool matchesWallet = walletId == -1 || data.walletId == walletId;
        bool matchesSource = sourceId == -1 || data.sourceId == sourceId;
        if(!matchesWallet || !matchesSource){
            continue;
        }

        std::string normalizedDate = data.date;
        date d{};
        if(!parsingDate(data.date, d) || !dateValid(d)){
            std::cout << "Invalid income transaction date.\n";
            return -1;
        }

        if(cmpDate(start, d) <= 0 &&
            cmpDate(d, end) <= 0){
            total += data.amount;
        }
    }
    return total;
}

void annualIncomeBreakdown(
    const IncomeTransaction* incomeList,
    int incomeCount,
    const IncomeSource* incomeSources,
    int sourceCount,
    int year
) {
    using namespace ConsoleUtils;
    if(year < 1 || year > 9999 || sourceCount < 0 || 
        (incomeList == nullptr && incomeCount != 0) || (incomeSources == nullptr && sourceCount != 0)){
        std::cout << RED << "[!] Invalid annual income breakdown input.\n" << RESET;
        return;
    }

    std::string yearText = std::to_string(year);
    yearText = std::string(4 - yearText.size(), '0') + yearText;
    std::string dateStart = "01/01/" + yearText;
    std::string dateEnd = "31/12/" + yearText;
    long long grandTotal = totalIncomeRange(incomeList, incomeCount, dateStart, dateEnd, -1);
    if(grandTotal == -1){
        return;
    }
    std::cout << "\n" << BOLD << CYAN << "INCOME BREAKDOWN - YEAR " << year << RESET
              << " (Total: " << GREEN << formatMoney(grandTotal) << RESET << ")\n";
    std::cout << DIM << "────────────────────────────────────────────────────────────────────────────────\n" << RESET;

    for (int i = 0; i < sourceCount; i++) {
        long long total = totalIncomeRange(
            incomeList, incomeCount, dateStart, dateEnd,
            -1, incomeSources[i].sourceID
        );
        if (total == -1) return;

        double pct = (grandTotal > 0) ? (static_cast<double>(total) / grandTotal) * 100.0 : 0.0;
        std::cout << fitText(incomeSources[i].sourceName, 24) << DIM << " │ " << RESET;
        printBar(total, grandTotal, 22, GREEN);
        std::cout << " " << std::right << std::setw(5) << std::fixed << std::setprecision(1) << pct << "%"
                  << DIM << " │ " << RESET << GREEN << fitText(formatMoney(total), 21, true) << RESET << '\n';
    }
    std::cout << DIM << "────────────────────────────────────────────────────────────────────────────────\n" << RESET;
}

long long totalExpenseRange(
    const ExpenseTransaction* expenseList,
    int expenseCount,
    const std::string& dateStart,
    const std::string& dateEnd,
    int walletId,
    int categoryId
) {
    if(expenseList == nullptr && expenseCount != 0){
        std::cout << ConsoleUtils::RED << "[!] Invalid expense list.\n" << ConsoleUtils::RESET;
        return -1;
    }

    std::string normalizedStart = dateStart;
    std::string normalizedEnd = dateEnd;
    date start{}, end{};
    if(!parsingDate(dateStart, start) ||
        !parsingDate(dateEnd, end) || !dateValid(start) || !dateValid(end)){
        std::cout << "Invalid start or end date.\n";
        return -1;
    }
    if(cmpDate(start, end) > 0){
        std::cout << ConsoleUtils::RED << "[!] Invalid date range.\n" << ConsoleUtils::RESET;
        return -1;
    }

    long long total = 0;
    for (int i = 0; i < expenseCount; i++) {
        const ExpenseTransaction& data = expenseList[i];

        bool matchesWallet = walletId == -1 || data.walletId == walletId;
        bool matchesCategory = categoryId == -1 || data.categoryId == categoryId;
        if(!matchesWallet || !matchesCategory){
            continue;
        }

        std::string normalizedDate = data.date;
        date d{};
        if(!parsingDate(data.date, d) || !dateValid(d)){
            std::cout << "Invalid expense transaction date.\n";
            return -1;
        }

        if(cmpDate(start, d) <= 0 &&
            cmpDate(d, end) <= 0){
            total += data.amount;
        }
    }
    return total;
}

void annualExpenseBreakdown(
    const ExpenseTransaction* expenseList,
    int expenseCount,
    const ExpenseCategory* expenseCategories,
    int categoryCount,
    int year
) {
    using namespace ConsoleUtils;
    if (year < 1 || year > 9999 || categoryCount < 0 ||
        (expenseList == nullptr && expenseCount != 0) || (expenseCategories == nullptr && categoryCount != 0)) {
        std::cout << RED << "[!] Invalid annual expense breakdown input.\n" << RESET;
        return;
    }

    std::string yearText = std::to_string(year);
    yearText = std::string(4 - yearText.size(), '0') + yearText;
    std::string dateStart = "01/01/" + yearText;
    std::string dateEnd = "31/12/" + yearText;

    long long grandTotal = totalExpenseRange(expenseList, expenseCount, dateStart, dateEnd);
    if (grandTotal == -1) return;

    std::cout << "\n" << BOLD << CYAN << "EXPENSE BREAKDOWN - YEAR " << year << RESET
              << " (Total: " << RED << formatMoney(grandTotal) << RESET << ")\n";
    std::cout << DIM << "────────────────────────────────────────────────────────────────────────────────\n" << RESET;

    for (int i = 0; i < categoryCount; i++) {
        long long total = totalExpenseRange(
            expenseList, expenseCount, dateStart, dateEnd,
            -1, expenseCategories[i].categoryID
        );
        if (total == -1) return;

        double pct = (grandTotal > 0) ? (static_cast<double>(total) / grandTotal) * 100.0 : 0.0;
        std::cout << fitText(expenseCategories[i].categoryName, 24) << DIM << " │ " << RESET;
        printBar(total, grandTotal, 22, RED);
        std::cout << " " << std::right << std::setw(5) << std::fixed << std::setprecision(1) << pct << "%"
                  << DIM << " │ " << RESET << RED << fitText(formatMoney(total), 21, true) << RESET << '\n';
    }
    std::cout << DIM << "────────────────────────────────────────────────────────────────────────────────\n" << RESET;
}

void timeOverview(
    const IncomeTransaction* incomeList,
    int incomeCount,
    const ExpenseTransaction* expenseList,
    int expenseCount,
    const std::string& dateStart,
    const std::string& dateEnd,
    int walletId
) {
    using namespace ConsoleUtils;
    long long income = totalIncomeRange(
        incomeList, incomeCount, dateStart, dateEnd, walletId
    );
    if(income == -1){
        return;
    }
    long long expense = totalExpenseRange(
        expenseList, expenseCount, dateStart, dateEnd, walletId
    );
    if(expense == -1){
        return;
    }
    long long net = income - expense;

    std::cout << "\n" << CYAN << "╭──────────────────────────────────────────────────────────────────────────────╮\n"
              << "│ " << BOLD << fitText("  PERIOD SUMMARY: " + dateStart + "  ->  " + dateEnd, 76) << RESET << CYAN << " │\n"
              << "├──────────────────────────────────────────────────────────────────────────────┤\n"
              << "│   " << RESET << "Total Income  : " << GREEN << fitText(formatMoney(income), 56, true) << RESET << CYAN << "   │\n"
              << "│   " << RESET << "Total Expense : " << RED   << fitText(formatMoney(expense), 56, true) << RESET << CYAN << "   │\n"
              << "│   " << RESET << "Net Balance   : " << (net >= 0 ? GREEN : RED) << BOLD << fitText(formatMoney(net), 56, true) << RESET << CYAN << "   │\n"
              << "╰──────────────────────────────────────────────────────────────────────────────╯\n" << RESET;
}

void annualOverview(
    const IncomeTransaction* incomeList,
    int incomeCount,
    const ExpenseTransaction* expenseList,
    int expenseCount,
    int year
) {
    if(year < 1 || year > 9999){
        std::cout << ConsoleUtils::RED << "[!] Invalid year.\n" << ConsoleUtils::RESET;
        return;
    }
    std::string yearText = std::to_string(year);
    yearText = std::string(4 - yearText.size(), '0') + yearText;
    std::cout << "\n" << ConsoleUtils::BOLD << ConsoleUtils::CYAN << "ANNUAL OVERVIEW - YEAR " << year << ConsoleUtils::RESET;
    timeOverview(incomeList, incomeCount, expenseList, expenseCount,
                 "01/01/" + yearText, "31/12/" + yearText);
}

void walletOverview(
    const IncomeTransaction* incomeList,
    int incomeCount,
    const ExpenseTransaction* expenseList,
    int expenseCount,
    const Wallet& wallet,
    const std::string& dateStart,
    const std::string& dateEnd
) {
    if(wallet.id <= 0){
        std::cout << ConsoleUtils::RED << "[!] Invalid wallet ID.\n" << ConsoleUtils::RESET;
        return;
    }
    std::cout << "\n" << ConsoleUtils::BOLD << ConsoleUtils::CYAN
              << "WALLET OVERVIEW: " << wallet.name << " (ID: " << wallet.id << ")" << ConsoleUtils::RESET;
    timeOverview(incomeList, incomeCount, expenseList, expenseCount,
                 dateStart, dateEnd, wallet.id);
}