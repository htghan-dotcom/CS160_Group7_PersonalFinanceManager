#include "Utils.h"

bool dateNormalization(std::string &dateStr) {
    for (char &c : dateStr) {
        if (c == '/') c = ' ';
    }

    std::stringstream ss(dateStr);
    std::string day, month, year;

    if (!(ss >> day >> month >> year)) {
        return false;
    }

    if (day.size() == 1) {
        day = "0" + day;
    }
    if (month.size() == 1) {
        month = "0" + month;
    }

    dateStr =  day + "/" + month + "/" + year;

    return true;
}

bool parsingDate(std::string &dateStr, date &d) {
    if (!dateNormalization(dateStr)) {
        return false;
    }
    d.day = (dateStr[0] - '0') * 10 + (dateStr[1] - '0');
    d.month = (dateStr[3] - '0') * 10 + (dateStr[4] - '0');
    d.year = (dateStr[6] - '0') * 1000 + (dateStr[7] - '0') * 100 + (dateStr[8] - '0') * 10 + (dateStr[9] - '0');
    return true;
}

bool leapYearValid(int year) {
    if (year % 4 == 0) {
        if (year % 100 == 0) {
            return year % 400 == 0;
        }
        return true;
    }
    return false;
}

bool dateValid(const date &d) {
    if (d.year < 0) {
        return false;
    }
    if (d.month < 1 || d.month > 12) {
        return false;
    }
    if (d.day < 1 || d.day > 31) {
        return false;
    }
    if (d.month == 2) {
        if (leapYearValid(d.year)) {
            return d.day <= 29;
        }
        return d.day <= 28;
    }
    if (d.month == 4 || d.month == 6 || d.month == 9 || d.month == 11) {
        return d.day <= 30;
    }
    return true;
}

int cmpDate(const date &d1, const date &d2) {
    if (d1.year != d2.year) {
        return d1.year < d2.year ? -1 : 1;
    }
    if (d1.month != d2.month) {
        return d1.month < d2.month ? -1 : 1;
    }
    if (d1.day != d2.day) {
        return d1.day < d2.day ? -1 : 1;
    }
    return 0;
}

std::string nameNormallization(std::string &name) {
    std::stringstream ss(name);
    std::string word, result;

    while (ss >> word) {
        if (!result.empty()) result += ' ';
        if (word[0] >= 'a' && word[0] <= 'z') word[0] -= 32;
        bool first = true;
        for (char &c : word) {
            if (first){
                first = false;
                continue;
            }
            
            if (c >= 'A' && c <= 'Z') c += 32;
        }
        result += word;
    }

    return result;
}
