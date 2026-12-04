#include "../include/ui/Menu.h"
#include "../include/ConsoleUtils.h"
#include "FileStorage.h"
#include <iostream>

int main() {
    ConsoleUtils::initConsole();

    MasterDataManager masterManager;
    Wallet* wallets = nullptr;
    int walletCount = 0;
    IncomeTransaction* incomeList = nullptr;
    int incomeCount = 0, incomeCapacity = 0;
    ExpenseTransaction* expenseList = nullptr;
    int expenseCount = 0, expenseCapacity = 0;
    RecurringTransaction* recurringList = nullptr;
    int recurringCount = 0;

    loadAllData(masterManager, wallets, walletCount,
        incomeList, incomeCount, incomeCapacity,
        expenseList, expenseCount, expenseCapacity,
        recurringList, recurringCount);

    MenuSystem::runMainLoop(masterManager, wallets, walletCount,
        incomeList, incomeCount, incomeCapacity,
        expenseList, expenseCount, expenseCapacity,
        recurringList, recurringCount);

    if (!saveAllData(masterManager, wallets, walletCount,
            incomeList, incomeCount, expenseList, expenseCount,
            recurringList, recurringCount)) {
        std::cerr << "Warning: Failed to save some data files.\n";
    }

    freeWallets(wallets, walletCount);
    freeIncomeList(incomeList, incomeCount, incomeCapacity);
    freeExpenseList(expenseList, expenseCount, expenseCapacity);
    delete[] recurringList;
    return 0;
}
