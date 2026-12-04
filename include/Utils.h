#pragma once

#include <iostream>
#include <string>
#include <sstream>

struct date {
    int day, month, year;
};

bool parsingDate(std::string &dateStr, date &d);

bool leapYearValid(int year);

bool dateValid(const date &d);

int cmpDate(const date &d1, const date &d2);

std::string nameNormallization(std::string &name);

bool dateNormalization(std::string &dateStr);



