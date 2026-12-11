#include "FileStorage.h"
#include "Utils.h"

#include <cstddef>
#include <fstream>

namespace {
    void writeString(std::ofstream& out, const std::string& str) {
        std::size_t len = str.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        if (len > 0) {
            out.write(str.data(), static_cast<std::streamsize>(len));
        }
    }

    bool readString(std::ifstream& in, std::string& str) {
        std::size_t len = 0;
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        if (!in.good()) {
            return false;
        }
        // Guard against corrupted lengths causing excessive allocations
        if (len > 10000000) {
            return false;
        }
        str.resize(len);
        if (len > 0) {
            in.read(&str[0], static_cast<std::streamsize>(len));
            if (!in.good()) {
                return false;
            }
        }
        return true;
    }
}

bool saveWallets(const Wallet* wallets, int walletCount, const std::string& filePath) {
    if (walletCount < 0 || (walletCount > 0 && !wallets)) {
        return false;
    }

    std::ofstream out(filePath, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    out.write(reinterpret_cast<const char*>(&walletCount), sizeof(walletCount));
    for (int i = 0; i < walletCount; ++i) {
        out.write(reinterpret_cast<const char*>(&wallets[i].id), sizeof(wallets[i].id));
        writeString(out, wallets[i].name);
        out.write(reinterpret_cast<const char*>(&wallets[i].balance), sizeof(wallets[i].balance));
    }

    return out.good();
}

bool loadWallets(Wallet*& wallets, int& walletCount, const std::string& filePath) {
    std::ifstream in(filePath, std::ios::binary);
    if (!in.is_open()) {
        return false;
    }

    int count = 0;
    in.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (!in.good() || count < 0) {
        return false;
    }

    Wallet* temp = (count > 0) ? new Wallet[count] : nullptr;
    for (int i = 0; i < count; ++i) {
        in.read(reinterpret_cast<char*>(&temp[i].id), sizeof(temp[i].id));
        if (!in.good() || !readString(in, temp[i].name)) {
            delete[] temp;
            return false;
        }
        temp[i].name = nameNormallization(temp[i].name);
        in.read(reinterpret_cast<char*>(&temp[i].balance), sizeof(temp[i].balance));
        if (!in.good()) {
            delete[] temp;
            return false;
        }
    }

    freeWallets(wallets, walletCount);
    wallets = temp;
    walletCount = count;
    return true;
}

bool saveIncomeSources(const IncomeSource* sources, int count, const std::string& filePath) {
    if (count < 0 || (count > 0 && !sources)) {
        return false;
    }

    std::ofstream out(filePath, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (int i = 0; i < count; ++i) {
        out.write(reinterpret_cast<const char*>(&sources[i].sourceID), sizeof(sources[i].sourceID));
        writeString(out, sources[i].sourceName);
    }

    return out.good();
}

bool loadIncomeSources(IncomeSource*& sources, int& count, int& capacity, const std::string& filePath) {
    std::ifstream in(filePath, std::ios::binary);
    if (!in.is_open()) {
        return false;
    }

    int loadedCount = 0;
    in.read(reinterpret_cast<char*>(&loadedCount), sizeof(loadedCount));
    if (!in.good() || loadedCount < 0) {
        return false;
    }

    // Keep minimum capacity of 10 so MasterDataManager::resizeIncomeSources() never doubles 0
    int newCapacity = (loadedCount > 10) ? loadedCount : 10;
    IncomeSource* temp = new IncomeSource[newCapacity];

    for (int i = 0; i < loadedCount; ++i) {
        in.read(reinterpret_cast<char*>(&temp[i].sourceID), sizeof(temp[i].sourceID));
        if (!in.good() || !readString(in, temp[i].sourceName)) {
            delete[] temp;
            return false;
        }
        temp[i].sourceName = nameNormallization(temp[i].sourceName);
    }

    delete[] sources;
    sources = temp;
    count = loadedCount;
    capacity = newCapacity;
    return true;
}

bool saveExpenseCategories(const ExpenseCategory* categories, int count, const std::string& filePath) {
    if (count < 0 || (count > 0 && categories == nullptr)) {
        return false;
    }

    std::ofstream out(filePath, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (int i = 0; i < count; ++i) {
        out.write(reinterpret_cast<const char*>(&categories[i].categoryID), sizeof(categories[i].categoryID));
        writeString(out, categories[i].categoryName);
    }

    return out.good();
}

bool loadExpenseCategories(ExpenseCategory*& categories, int& count, int& capacity, const std::string& filePath) {
    std::ifstream in(filePath, std::ios::binary);
    if (!in.is_open()) {
        return false;
    }

    int loadedCount = 0;
    in.read(reinterpret_cast<char*>(&loadedCount), sizeof(loadedCount));
    if (!in.good() || loadedCount < 0) {
        return false;
    }

    // Keep minimum capacity of 10 so MasterDataManager::resizeExpenseCategories() never doubles 0
    int newCapacity = (loadedCount > 10) ? loadedCount : 10;
    ExpenseCategory* temp = new ExpenseCategory[newCapacity];

    for (int i = 0; i < loadedCount; ++i) {
        in.read(reinterpret_cast<char*>(&temp[i].categoryID), sizeof(temp[i].categoryID));
        if (!in.good() || !readString(in, temp[i].categoryName)) {
            delete[] temp;
            return false;
        }
        temp[i].categoryName = nameNormallization(temp[i].categoryName);
    }

    delete[] categories;
    categories = temp;
    count = loadedCount;
    capacity = newCapacity;
    return true;
}

bool saveIncomeTransactions(const IncomeTransaction* list, int count, const std::string& filePath) {
    if (count < 0 || (count > 0 && !list)) {
        return false;
    }

    std::ofstream out(filePath, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (int i = 0; i < count; ++i) {
        out.write(reinterpret_cast<const char*>(&list[i].id), sizeof(list[i].id));
        writeString(out, list[i].date);
        out.write(reinterpret_cast<const char*>(&list[i].sourceId), sizeof(list[i].sourceId));
        out.write(reinterpret_cast<const char*>(&list[i].amount), sizeof(list[i].amount));
        out.write(reinterpret_cast<const char*>(&list[i].walletId), sizeof(list[i].walletId));
        writeString(out, list[i].description);
    }

    return out.good();
}

bool loadIncomeTransactions(IncomeTransaction*& list, int& count, int& capacity, const std::string& filePath) {
    std::ifstream in(filePath, std::ios::binary);
    if (!in.is_open()) {
        return false;
    }

    int loadedCount = 0;
    in.read(reinterpret_cast<char*>(&loadedCount), sizeof(loadedCount));
    if (!in.good() || loadedCount < 0) {
        return false;
    }

    IncomeTransaction* temp = (loadedCount > 0) ? new IncomeTransaction[loadedCount] : nullptr;
    for (int i = 0; i < loadedCount; ++i) {
        in.read(reinterpret_cast<char*>(&temp[i].id), sizeof(temp[i].id));
        if (!in.good() || !readString(in, temp[i].date)) {
            delete[] temp;
            return false;
        }
        in.read(reinterpret_cast<char*>(&temp[i].sourceId), sizeof(temp[i].sourceId));
        in.read(reinterpret_cast<char*>(&temp[i].amount), sizeof(temp[i].amount));
        in.read(reinterpret_cast<char*>(&temp[i].walletId), sizeof(temp[i].walletId));
        if (!in.good() || !readString(in, temp[i].description)) {
            delete[] temp;
            return false;
        }
    }

    freeIncomeList(list, count, capacity);
    list = temp;
    count = loadedCount;
    capacity = loadedCount;
    return true;
}

bool saveExpenseTransactions(const ExpenseTransaction* list, int count, const std::string& filePath) {
    if (count < 0 || (count > 0 && !list)) {
        return false;
    }

    std::ofstream out(filePath, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (int i = 0; i < count; ++i) {
        out.write(reinterpret_cast<const char*>(&list[i].id), sizeof(list[i].id));
        writeString(out, list[i].date);
        out.write(reinterpret_cast<const char*>(&list[i].categoryId), sizeof(list[i].categoryId));
        out.write(reinterpret_cast<const char*>(&list[i].amount), sizeof(list[i].amount));
        out.write(reinterpret_cast<const char*>(&list[i].walletId), sizeof(list[i].walletId));
        writeString(out, list[i].description);
    }

    return out.good();
}

bool loadExpenseTransactions(ExpenseTransaction*& list, int& count, int& capacity, const std::string& filePath) {
    std::ifstream in(filePath, std::ios::binary);
    if (!in.is_open()) {
        return false;
    }

    int loadedCount = 0;
    in.read(reinterpret_cast<char*>(&loadedCount), sizeof(loadedCount));
    if (!in.good() || loadedCount < 0) {
        return false;
    }

    ExpenseTransaction* temp = (loadedCount > 0) ? new ExpenseTransaction[loadedCount] : nullptr;
    for (int i = 0; i < loadedCount; ++i) {
        in.read(reinterpret_cast<char*>(&temp[i].id), sizeof(temp[i].id));
        if (!in.good() || !readString(in, temp[i].date)) {
            delete[] temp;
            return false;
        }
        in.read(reinterpret_cast<char*>(&temp[i].categoryId), sizeof(temp[i].categoryId));
        in.read(reinterpret_cast<char*>(&temp[i].amount), sizeof(temp[i].amount));
        in.read(reinterpret_cast<char*>(&temp[i].walletId), sizeof(temp[i].walletId));
        if (!in.good() || !readString(in, temp[i].description)) {
            delete[] temp;
            return false;
        }
    }

    freeExpenseList(list, count, capacity);
    list = temp;
    count = loadedCount;
    capacity = loadedCount;
    return true;
}

bool saveRecurringTransactions(const RecurringTransaction* list, int count, const std::string& filePath) {
    if (count < 0 || (count > 0 && !list)) {
        return false;
    }

    std::ofstream out(filePath, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (int i = 0; i < count; i++) {
        out.write(reinterpret_cast<const char*>(&list[i].isIncome), sizeof(list[i].isIncome));
        out.write(reinterpret_cast<const char*>(&list[i].walletId), sizeof(list[i].walletId));
        out.write(reinterpret_cast<const char*>(&list[i].sourceOrCategoryId), sizeof(list[i].sourceOrCategoryId));
        out.write(reinterpret_cast<const char*>(&list[i].amount), sizeof(list[i].amount));
        writeString(out, list[i].description);
        writeString(out, list[i].startDate);
        writeString(out, list[i].endDate);
        out.write(reinterpret_cast<const char*>(&list[i].lastCreatedCycle), sizeof(list[i].lastCreatedCycle));
    }

    return out.good();
}

bool loadRecurringTransactions(RecurringTransaction*& list, int& count, const std::string& filePath) {
    std::ifstream in(filePath, std::ios::binary);
    if (!in.is_open()) {
        return false;
    }

    int loadedCount = 0;
    in.read(reinterpret_cast<char*>(&loadedCount), sizeof(loadedCount));
    if (!in.good() || loadedCount < 0) {
        return false;
    }

    RecurringTransaction* temp = (loadedCount > 0) ? new RecurringTransaction[loadedCount] : nullptr;
    for (int i = 0; i < loadedCount; ++i) {
        in.read(reinterpret_cast<char*>(&temp[i].isIncome), sizeof(temp[i].isIncome));
        in.read(reinterpret_cast<char*>(&temp[i].walletId), sizeof(temp[i].walletId));
        in.read(reinterpret_cast<char*>(&temp[i].sourceOrCategoryId), sizeof(temp[i].sourceOrCategoryId));
        in.read(reinterpret_cast<char*>(&temp[i].amount), sizeof(temp[i].amount));
        if (!in.good() ||
            !readString(in, temp[i].description) ||
            !readString(in, temp[i].startDate) ||
            !readString(in, temp[i].endDate)) {
            delete[] temp;
            return false;
        }
        in.read(reinterpret_cast<char*>(&temp[i].lastCreatedCycle), sizeof(temp[i].lastCreatedCycle));
        if (!in.good()) {
            delete[] temp;
            return false;
        }
    }

    delete[] list;
    list = temp;
    count = loadedCount;
    return true;
}

bool saveAllData(
    const MasterDataManager& masterManager,
    const Wallet* wallets, int walletCount,
    const IncomeTransaction* incomeList, int incomeCount,
    const ExpenseTransaction* expenseList, int expenseCount,
    const RecurringTransaction* recurringList, int recurringCount
) {
    bool allOk = true;
    if (!saveWallets(wallets, walletCount)) {
        allOk = false;
    }
    if (!saveIncomeSources(masterManager.incomeSources, masterManager.incomeCount)) {
        allOk = false;
    }
    if (!saveExpenseCategories(masterManager.expenseCategories, masterManager.expenseCount)) {
        allOk = false;
    }
    if (!saveIncomeTransactions(incomeList, incomeCount)) {
        allOk = false;
    }
    if (!saveExpenseTransactions(expenseList, expenseCount)) {
        allOk = false;
    }
    if (!saveRecurringTransactions(recurringList, recurringCount)) {
        allOk = false;
    }
    return allOk;
}

void loadAllData(
    MasterDataManager& masterManager,
    Wallet*& wallets, int& walletCount,
    IncomeTransaction*& incomeList, int& incomeCount, int& incomeCapacity,
    ExpenseTransaction*& expenseList, int& expenseCount, int& expenseCapacity,
    RecurringTransaction*& recurringList, int& recurringCount
) {
    loadWallets(wallets, walletCount);
    loadIncomeSources(masterManager.incomeSources, masterManager.incomeCount, masterManager.incomeCapacity);
    loadExpenseCategories(masterManager.expenseCategories, masterManager.expenseCount, masterManager.expenseCapacity);
    loadIncomeTransactions(incomeList, incomeCount, incomeCapacity);
    loadExpenseTransactions(expenseList, expenseCount, expenseCapacity);
    loadRecurringTransactions(recurringList, recurringCount);
}
