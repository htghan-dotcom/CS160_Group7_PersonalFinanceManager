#include "managers/MasterDataManager.h"

namespace {
    std::string readNonEmptyLine(const std::string& prompt) {
        std::string input;
        do {
            std::cout << prompt;
            if (!std::getline(std::cin, input)) {
                return "";
            }
            if (input.find_first_not_of(" \t\r") == std::string::npos) {
                std::cout << "Name cannot be empty. Please try again.\n";
            }
        } while (input.find_first_not_of(" \t\r") == std::string::npos);
        return input;
    }
}

bool MasterDataManager::isIncomeSourceIdExists(int id){
    //Check if the new sourceID is in the database
    for (int i = 0; i < incomeCount; i++){
        if (incomeSources[i].sourceID == id){
            return true;
        }
    }
    return false;
}

bool MasterDataManager::isExpenseCategoryExists(int id){
    //Check if the new categoryID is in the database
    for (int i = 0; i < expenseCount; i++){
        if (expenseCategories[i].categoryID == id){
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
    int newCapacity = expenseCapacity* 2;
    ExpenseCategory* newArray = new ExpenseCategory[newCapacity]; 

    for (int i = 0; i < expenseCount; ++i) {
        newArray[i] = expenseCategories[i]; 
    }

    delete[] expenseCategories;          
    expenseCategories = newArray;       
    expenseCapacity = newCapacity;    
}

void MasterDataManager::addIncomeSource(){

        //Ask the user to enter the new Income Source ID

        std::cout << "\nEnter New Income Source ID (A Positive Integer): ";
        int sourceID;
        while (!(std::cin>>sourceID) || sourceID <= 0){
            if (std::cin.eof()) {
            return;
        }
            std::cin.clear();
            std::cin.ignore(10000,'\n');
            std::cout << "Invalid Value!. Re-enter New Income Source ID (A Positive Integer): ";
        } 

        if (isIncomeSourceIdExists(sourceID)) {
            std::cout << "ID Exists. Please Re-enter!\n";
            return;
        }
        //Ask the user to enter the new Source Name

        std::cin.ignore(10000, '\n');
        std::string name = readNonEmptyLine("Enter New Income Source Name: ");
        if (name.empty()) {
            return;
        }
        //Create new income source

        if (incomeCount == incomeCapacity){
            resizeIncomeSources();
        }
        incomeSources[incomeCount] = IncomeSource(sourceID,name);
        incomeCount++;
        //Notify the user that the new income source is added successfully

        std::cout << "Added Income Source Successfully!\n";

    }

void MasterDataManager::addExpenseCategory(){

    //Ask the user to enter the new Expense Category ID

    std::cout <<  "\nEnter New Expense Category ID (A Positive Integer): ";
    int categoryID;
    while (!(std::cin >> categoryID) || categoryID <= 0){
        if (std::cin.eof()) {
        return;
        }
        std::cin.clear();
        std::cin.ignore(10000,'\n');
        std::cout << "Invalid Value!. Re-enter New Expense Category ID (A Positive Integer): ";
    }

    //Check if the Expense Category ID exists

    if (isExpenseCategoryExists(categoryID)) {
            std::cout << "ID Exists. Please Re-enter!\n";
            return;
    }

    // Ask the user to enter the new Category Name
    
    std::cin.ignore(10000,'\n');
    std::string name = readNonEmptyLine("Enter New Expense Category Name: ");
    if (name.empty()) {
        return;
    }

    //Create new Expense Category

    if (expenseCount == expenseCapacity){
        resizeExpenseCategories();
    }
    expenseCategories[expenseCount] = ExpenseCategory(categoryID, name);
    expenseCount++;
    //Notify the user that the new expense category is added successfully

    std::cout << "Added Expense Category Successfully!\n";
}

void MasterDataManager::displayIncomeSources() const{

    //Check if the Income Sources List is empty

    if (incomeCount == 0){
        std::cout << "Income Sources List Is Empty!\n";
        return;
    }

    //Print the Income Sources list

    std::cout << "\n========================INCOME SOURCES LIST========================\n";
    std::cout << "\n+----------+------------------------------------------------------+\n";
    std::cout << "| "<<std::left << std::setw(8) << "ID" << " | " << std::setw(52) << "INCOME SOURCE NAME" << " |\n";
    std::cout << "+----------+------------------------------------------------------+\n";

    for (int i = 0; i < incomeCount; i++){
        std::cout << "| "<<std::left << std::setw(8) << incomeSources[i].sourceID << " | " << std::setw(52) << incomeSources[i].sourceName << " |\n";
    }

    std::cout << "+----------+------------------------------------------------------+\n";
    std::cout << "Total: " << incomeCount << " income sources.\n";
}

void MasterDataManager::displayExpenseCategories() const{

    //Check if the Expense Categories List is empty

    if (expenseCount == 0){
        std::cout << "Expense Categories List Is Empty!\n";
        return;
    }

    //Print the Expense Categories list

    std::cout << "\n=====================EXPENSE CATEGORIES LIST======================\n";
    std::cout << "\n+----------+-----------------------------------------------------+\n";
    std::cout << "| "<<std::left << std::setw(8) << "ID" << " | " << std::setw(51) << "EXPENSE CATEGORY NAME" << " |\n";
    std::cout << "+----------+-----------------------------------------------------+\n";

    for (int i = 0; i < expenseCount; i++){
        std::cout << "| "<<std::left << std::setw(8) << expenseCategories[i].categoryID << " | " << std::setw(51) << expenseCategories[i].categoryName << " |\n";
    }

    std::cout << "+----------+-----------------------------------------------------+\n";
    std::cout << "Total: " << expenseCount << " expense categories.\n";
}

bool MasterDataManager::deleteIncomeSource(int id){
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
    std::cout << "\nEnter Income Source ID to update: ";
    int id;
    while (!(std::cin >> id) || id <= 0) {
        if(std::cin.eof()){
            return;
        }
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid Value!. Re-enter Income Source ID: ";
    }

    for (int i = 0; i < incomeCount; ++i) {
        if (incomeSources[i].sourceID == id) {
            std::cin.ignore(10000, '\n'); 
            incomeSources[i].sourceName = readNonEmptyLine("Enter New Income Source Name: ");
            if (incomeSources[i].sourceName.empty()) {
                return;
            }
            std::cout << "Updated Income Source Successfully!\n";
            return;
        }
    }

    std::cout << "ID not found!\n";
}

void MasterDataManager::updateExpenseCategory() {
    std::cout << "\nEnter Expense Category ID to update: ";
    int id;
    while (!(std::cin >> id) || id <= 0) {
        if(std::cin.eof()){
            return;
        }
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid Value!. Re-enter Expense Category ID: ";
    }

    for (int i = 0; i < expenseCount; ++i) {
        if (expenseCategories[i].categoryID == id) {
            std::cin.ignore(10000, '\n');
            expenseCategories[i].categoryName = readNonEmptyLine("Enter New Expense Category Name: ");
            if (expenseCategories[i].categoryName.empty()) {
                return;
            }
            std::cout << "Updated Expense Category Successfully!\n";
            return;
        }
    }

    std::cout << "ID not found!\n";
}