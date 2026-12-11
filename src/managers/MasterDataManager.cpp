#include "managers/MasterDataManager.h"
#include "ConsoleUtils.h"
#include "Utils.h"
#include <limits>

namespace {
    std::string readNonEmptyLine(const std::string& prompt) {
        std::string input;
        do {
            std::cout << prompt;
            if (!std::getline(std::cin, input)) {
                return "";
            }
            if (input.find_first_not_of(" \t\r") == std::string::npos) {
                std::cout << ConsoleUtils::RED << "Name cannot be empty. Please try again.\n" << ConsoleUtils::RESET;
            }
        } while (input.find_first_not_of(" \t\r") == std::string::npos);
        return input;
    }

    int suggestNextSourceId(const IncomeSource* list, int count) {
        int maxId = 0;
        for (int i = 0; i < count; ++i) {
            if (list[i].sourceID > maxId) maxId = list[i].sourceID;
        }
        return maxId + 1;
    }

    int suggestNextCategoryId(const ExpenseCategory* list, int count) {
        int maxId = 0;
        for (int i = 0; i < count; ++i) {
            if (list[i].categoryID > maxId) maxId = list[i].categoryID;
        }
        return maxId + 1;
    }
}

bool MasterDataManager::isIncomeSourceIdExists(int id) {
    for (int i = 0; i < incomeCount; i++) {
        if (incomeSources[i].sourceID == id) {
            return true;
        }
    }
    return false;
}

bool MasterDataManager::isExpenseCategoryExists(int id) {
    for (int i = 0; i < expenseCount; i++) {
        if (expenseCategories[i].categoryID == id) {
            return true;
        }
    }
    return false;
}

void MasterDataManager::resizeIncomeSources() {
    int newCapacity = incomeCapacity * 2;
    IncomeSource* newArray = new IncomeSource[newCapacity];

    for (int i = 0; i < incomeCount; ++i) {
        newArray[i] = incomeSources[i];
    }

    delete[] incomeSources;
    incomeSources = newArray;
    incomeCapacity = newCapacity;
}

void MasterDataManager::resizeExpenseCategories() {
    int newCapacity = expenseCapacity * 2;
    ExpenseCategory* newArray = new ExpenseCategory[newCapacity];

    for (int i = 0; i < expenseCount; ++i) {
        newArray[i] = expenseCategories[i];
    }

    delete[] expenseCategories;
    expenseCategories = newArray;
    expenseCapacity = newCapacity;
}

void MasterDataManager::addIncomeSource() {
    using namespace ConsoleUtils;
    int suggested = suggestNextSourceId(incomeSources, incomeCount);
    std::cout << "\n" << CYAN << "Enter New Income Source ID " << DIM << "(suggested " << suggested << "): " << RESET;

    int sourceID;
    while (!(std::cin >> sourceID) || sourceID <= 0) {
        if (std::cin.eof()) {
            return;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << RED << "Invalid ID! Enter a positive integer (>= 1): " << RESET;
    }

    if (isIncomeSourceIdExists(sourceID)) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << RED << "[!] ID " << sourceID << " already exists.\n" << RESET;
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string name = readNonEmptyLine(std::string(CYAN) + "Enter New Income Source Name: " + RESET);
    name = nameNormallization(name);
    if (name.empty()) {
        return;
    }

    if (incomeCount == incomeCapacity) {
        resizeIncomeSources();
    }
    incomeSources[incomeCount++] = IncomeSource(sourceID, name);
    std::cout << GREEN << "[✓] Added income source \"" << name << "\" (ID: " << sourceID << ").\n" << RESET;
}

void MasterDataManager::addExpenseCategory() {
    using namespace ConsoleUtils;
    int suggested = suggestNextCategoryId(expenseCategories, expenseCount);
    std::cout << "\n" << CYAN << "Enter New Expense Category ID " << DIM << "(suggested " << suggested << "): " << RESET;

    int categoryID;
    while (!(std::cin >> categoryID) || categoryID <= 0) {
        if (std::cin.eof()) {
            return;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << RED << "Invalid ID! Enter a positive integer (>= 1): " << RESET;
    }

    if (isExpenseCategoryExists(categoryID)) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << RED << "[!] ID " << categoryID << " already exists.\n" << RESET;
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string name = readNonEmptyLine(std::string(CYAN) + "Enter New Expense Category Name: " + RESET);
    name = nameNormallization(name);
    if (name.empty()) {
        return;
    }

    if (expenseCount == expenseCapacity) {
        resizeExpenseCategories();
    }
    expenseCategories[expenseCount++] = ExpenseCategory(categoryID, name);
    std::cout << GREEN << "[✓] Added expense category \"" << name << "\" (ID: " << categoryID << ").\n" << RESET;
}

void MasterDataManager::displayIncomeSources() const {
    using namespace ConsoleUtils;

    std::cout << CYAN << "╭──────────────────────────────────────────────────────────────────────────────╮\n"
              << "│ " << BOLD << GREEN << fitText("                     INCOME SOURCES MANAGEMENT", 76) << RESET << CYAN << " │\n"
              << "├────────┬─────────────────────────────────────────────────────────────────────┤\n"
              << "│ " << RESET << BOLD << fitText("ID", 6) << RESET << CYAN
              << " │ " << RESET << BOLD << fitText("INCOME SOURCE NAME", 67) << RESET << CYAN << " │\n"
              << "├────────┼─────────────────────────────────────────────────────────────────────┤\n" << RESET;

    if (incomeCount == 0) {
        std::cout << CYAN << "│ " << RESET << YELLOW
                  << fitText("No income sources yet. Select [1] Add Source below to create one.", 76)
                  << RESET << CYAN << " │\n" << RESET;
    } else {
        for (int i = 0; i < incomeCount; i++) {
            std::cout << CYAN << "│ " << RESET << fitText(std::to_string(incomeSources[i].sourceID), 6)
                      << CYAN << " │ " << RESET << fitText(incomeSources[i].sourceName, 67)
                      << CYAN << " │\n" << RESET;
        }
    }

    std::cout << CYAN << "├────────┴─────────────────────────────────────────────────────────────────────┤\n"
              << "│ " << RESET << DIM << fitText("Total: " + std::to_string(incomeCount) + " income source(s)", 76) << RESET << CYAN << " │\n"
              << "╰──────────────────────────────────────────────────────────────────────────────╯\n" << RESET;
}

void MasterDataManager::displayExpenseCategories() const {
    using namespace ConsoleUtils;

    std::cout << CYAN << "╭──────────────────────────────────────────────────────────────────────────────╮\n"
              << "│ " << BOLD << RED << fitText("                    EXPENSE CATEGORIES MANAGEMENT", 76) << RESET << CYAN << " │\n"
              << "├────────┬─────────────────────────────────────────────────────────────────────┤\n"
              << "│ " << RESET << BOLD << fitText("ID", 6) << RESET << CYAN
              << " │ " << RESET << BOLD << fitText("EXPENSE CATEGORY NAME", 67) << RESET << CYAN << " │\n"
              << "├────────┼─────────────────────────────────────────────────────────────────────┤\n" << RESET;

    if (expenseCount == 0) {
        std::cout << CYAN << "│ " << RESET << YELLOW
                  << fitText("No expense categories yet. Select [1] Add Category below to create one.", 76)
                  << RESET << CYAN << " │\n" << RESET;
    } else {
        for (int i = 0; i < expenseCount; i++) {
            std::cout << CYAN << "│ " << RESET << fitText(std::to_string(expenseCategories[i].categoryID), 6)
                      << CYAN << " │ " << RESET << fitText(expenseCategories[i].categoryName, 67)
                      << CYAN << " │\n" << RESET;
        }
    }

    std::cout << CYAN << "├────────┴─────────────────────────────────────────────────────────────────────┤\n"
              << "│ " << RESET << DIM << fitText("Total: " + std::to_string(expenseCount) + " expense category(s)", 76) << RESET << CYAN << " │\n"
              << "╰──────────────────────────────────────────────────────────────────────────────╯\n" << RESET;
}

bool MasterDataManager::deleteIncomeSource(int id) {
    int foundIndex = -1;
    for (int i = 0; i < incomeCount; ++i) {
        if (incomeSources[i].sourceID == id) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        return false;
    }

    for (int i = foundIndex; i < incomeCount - 1; ++i) {
        incomeSources[i] = incomeSources[i + 1];
    }

    incomeCount--;
    return true;
}

bool MasterDataManager::deleteExpenseCategory(int id) {
    int foundIndex = -1;
    for (int i = 0; i < expenseCount; ++i) {
        if (expenseCategories[i].categoryID == id) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        return false;
    }

    for (int i = foundIndex; i < expenseCount - 1; ++i) {
        expenseCategories[i] = expenseCategories[i + 1];
    }

    expenseCount--;
    return true;
}

void MasterDataManager::updateIncomeSource() {
    using namespace ConsoleUtils;
    if (incomeCount == 0) {
        std::cout << YELLOW << "[!] No income sources available to rename.\n" << RESET;
        return;
    }

    std::cout << "\n" << CYAN << "Enter Income Source ID to rename: " << RESET;
    int id;
    while (!(std::cin >> id) || id <= 0) {
        if (std::cin.eof()) {
            return;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << RED << "Invalid ID! Re-enter Income Source ID: " << RESET;
    }

    for (int i = 0; i < incomeCount; ++i) {
        if (incomeSources[i].sourceID == id) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << DIM << "Current name: " << incomeSources[i].sourceName << "\n" << RESET;
            std::string newName = readNonEmptyLine(std::string(CYAN) + "Enter New Income Source Name: " + RESET);
            newName = nameNormallization(newName);
            if (newName.empty()) {
                return;
            }
            incomeSources[i].sourceName = newName;
            std::cout << GREEN << "[✓] Updated income source successfully.\n" << RESET;
            return;
        }
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << RED << "[!] ID not found.\n" << RESET;
}

void MasterDataManager::updateExpenseCategory() {
    using namespace ConsoleUtils;
    if (expenseCount == 0) {
        std::cout << YELLOW << "[!] No expense categories available to rename.\n" << RESET;
        return;
    }

    std::cout << "\n" << CYAN << "Enter Expense Category ID to rename: " << RESET;
    int id;
    while (!(std::cin >> id) || id <= 0) {
        if (std::cin.eof()) {
            return;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << RED << "Invalid ID! Re-enter Expense Category ID: " << RESET;
    }

    for (int i = 0; i < expenseCount; ++i) {
        if (expenseCategories[i].categoryID == id) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << DIM << "Current name: " << expenseCategories[i].categoryName << "\n" << RESET;
            std::string newName = readNonEmptyLine(std::string(CYAN) + "Enter New Expense Category Name: " + RESET);
            newName = nameNormallization(newName);
            if (newName.empty()) {
                return;
            }
            expenseCategories[i].categoryName = newName;
            std::cout << GREEN << "[✓] Updated expense category successfully.\n" << RESET;
            return;
        }
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << RED << "[!] ID not found.\n" << RESET;
}