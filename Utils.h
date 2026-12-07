#ifndef UTILS_H
#define UTILS_H

#include <iostream>

char* copyString(const char* s);

char* readLine(std::istream& is);

int parseInt(const char* s);

char* readText(const char* prompt);

int readInt(const char* prompt, int lo, int hi);

bool isLeapYear(int year);

int daysInMonth(int month, int year);

int compareIgnoreCase(const char* a, const char* b);

#endif
