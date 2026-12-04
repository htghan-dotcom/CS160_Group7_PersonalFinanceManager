#pragma once

#include <string>
#include "Wallet.h"
#include "Transaction.h"
#include "Recurring.h"
#include "managers/MasterDataManager.h"

// Wallets
bool saveWallets(const Wallet* wallets, int walletCount, const std::string& filePath = "wallets.bin");
bool loadWallets(Wallet*& wallets, int& walletCount, const std::string& filePath = "wallets.bin");

// Master Data (Income Sources & Expense Categories)
bool saveIncomeSources(const IncomeSource* sources, int count, const std::string& filePath = "income_sources.bin");
bool loadIncomeSources(IncomeSource*& sources, int& count, int& capacity, const std::string& filePath = "income_sources.bin");

bool saveExpenseCategories(const ExpenseCategory* categories, int count, const std::string& filePath = "expense_categories.bin");
bool loadExpenseCategories(ExpenseCategory*& categories, int& count, int& capacity, const std::string& filePath = "expense_categories.bin");

// Transactions
bool saveIncomeTransactions(const IncomeTransaction* list, int count, const std::string& filePath = "income_transactions.bin");
bool loadIncomeTransactions(IncomeTransaction*& list, int& count, int& capacity, const std::string& filePath = "income_transactions.bin");

bool saveExpenseTransactions(const ExpenseTransaction* list, int count, const std::string& filePath = "expense_transactions.bin");
bool loadExpenseTransactions(ExpenseTransaction*& list, int& count, int& capacity, const std::string& filePath = "expense_transactions.bin");

// Recurring Transactions
bool saveRecurringTransactions(const RecurringTransaction* list, int count, const std::string& filePath = "recurring_transactions.bin");
bool loadRecurringTransactions(RecurringTransaction*& list, int& count, const std::string& filePath = "recurring_transactions.bin");

// Helpers for saving/loading all application data
bool saveAllData(
    const MasterDataManager& masterManager,
    const Wallet* wallets, int walletCount,
    const IncomeTransaction* incomeList, int incomeCount,
    const ExpenseTransaction* expenseList, int expenseCount,
    const RecurringTransaction* recurringList, int recurringCount
);

void loadAllData(
    MasterDataManager& masterManager,
    Wallet*& wallets, int& walletCount,
    IncomeTransaction*& incomeList, int& incomeCount, int& incomeCapacity,
    ExpenseTransaction*& expenseList, int& expenseCount, int& expenseCapacity,
    RecurringTransaction*& recurringList, int& recurringCount
);
