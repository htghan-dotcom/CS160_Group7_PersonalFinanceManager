#include "Recurring.h"
namespace {
    std::string formatDate(const date& d) {
        std::string dayStr = (d.day < 10 ? "0" : "") + std::to_string(d.day);
        std::string monthStr = (d.month < 10 ? "0" : "") + std::to_string(d.month);
        std::string yearStr = std::to_string(d.year);
        if (yearStr.size() < 4) {
            yearStr = std::string(4 - yearStr.size(), '0') + yearStr;
        }
        return dayStr + "/" + monthStr + "/" + yearStr;
    }
}

bool recurringTransactionDue(
    const RecurringTransaction& recurring,
    const std::string& currentDate, std::string& transactionDate
) {
    std::string normalizedCurrentDate = currentDate;
    std::string normalizedStartDate = recurring.startDate;
    std::string normalizedEndDate = recurring.endDate;
    date today{}, start{}, end{};
    if(!parsingDate(normalizedCurrentDate, today) || !dateValid(today) || today.year < 1 ||
        !parsingDate(normalizedStartDate, start) || !dateValid(start) || start.year < 1){
        return false;
    }
    if(!recurring.endDate.empty() &&
        (!parsingDate(normalizedEndDate, end) || !dateValid(end) || cmpDate(start, end) > 0)){
        return false;
    }
    int year = start.year;
    int month = start.month;
    if (recurring.lastCreatedCycle > 0) {
        year = recurring.lastCreatedCycle / 100;
        month = (recurring.lastCreatedCycle % 100) + 1;
        if (month > 12) {
            month = 1;
            year++;
        }
    }
    int currentCycle = today.year * 100 + today.month;
    if(year * 100 + month > currentCycle){
        return false;
    }

    date due{start.day, month, year};
    while (!dateValid(due)) {
        due.day--;
    }
    if (cmpDate(due, start) < 0 || cmpDate(today, due) < 0) {
        return false;
    }
    if (!recurring.endDate.empty() && cmpDate(due, end) > 0) {
        return false;
    }

    transactionDate = formatDate(due);
    return true;
}

int processRecurringTransactions(
    RecurringTransaction* list, int count, const std::string& currentDate,
    IncomeTransaction*& incomeList, int& incomeCount, int& incomeCapacity,
    ExpenseTransaction*& expenseList, int& expenseCount, int& expenseCapacity,
    Wallet* wallets, int walletCount
) {
    std::string normalizedCurrentDate = currentDate;
    date today{};
    if((list == nullptr && count != 0) ||
        !parsingDate(normalizedCurrentDate, today) || !dateValid(today) || today.year < 1){
        return -1;
    }

    int added = 0;
    for (int i = 0; i < count; i++) {
        RecurringTransaction& recurring = list[i];
        std::string transactionDate;
        while (recurringTransactionDue(recurring, currentDate, transactionDate)) {
            bool created = false;
            if (recurring.isIncome) {
                created = recordIncome(incomeList, incomeCount, incomeCapacity,
                    transactionDate, recurring.sourceOrCategoryId, recurring.amount,
                    recurring.walletId, recurring.description,
                    wallets, walletCount);
            } else {
                created = recordExpense(expenseList, expenseCount, expenseCapacity,
                    transactionDate, recurring.sourceOrCategoryId, recurring.amount,
                    recurring.walletId, recurring.description,
                    wallets, walletCount);
            }

            if (!created) {
                break;
            }

            date processedDate{};
            parsingDate(transactionDate, processedDate);
            recurring.lastCreatedCycle = processedDate.year * 100 + processedDate.month;
            added++;
        }
    }
    return added;
}
