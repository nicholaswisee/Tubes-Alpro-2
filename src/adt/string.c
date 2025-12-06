#include "main.h"

int StrLen(const char str[]) {
    int i = 0;
    while (str[i] != '\n' && str[i] != '\0') {
        i++;
    }
    return i;
}

boolean StrCaseCmp(const char str1[], const char str2[]) {
    if (StrLen(str1) != StrLen(str2))
        return false;
    else {
        for (int i = 0; i < StrLen(str1); i++) {
            if (str1[i] != str2[i]) {
                return false;
            }
        }
        return true;
    }
}

boolean StrCmp(const char str1[], const char str2[]) {
    if (StrLen(str1) != StrLen(str2))
        return false;
    else {
        for (int i = 0; i < StrLen(str1); i++) {
            if (ToLower(str1[i]) != ToLower(str2[i])) {
                return false;
            }
        }
        return true;
    }
}

void StrCpy(const char str1[], char str2[]) {
    int i = 0;
    while (str1[i] != '\0') {
        str2[i] = str1[i];
        i++;
    }
    str2[i] = '\0';
}

void StrNCpy(const char* str1, char* str2, int size) {
    if (size <= 0)
        return;
    int i = 0;
    while (i < size - 1 && str1[i] != '\0') {
        str2[i] = str1[i];
        i++;
    }
    str2[i] = '\0';
}

void StrClr(char str[]) {
    int i = 0;
    while (str[i] != '\0') {
        str[i] = '\0';
        i++;
    }
}

void PrintLStr(char** lstr) {
    int i = 0;
    while (lstr[i][0] != '\0') {
        printf("%s; ", lstr[i]);
        i++;
    }
    printf("\n");
}

void ConcatStr(char str1[], char str2[], char result[]) {
    int i = 0;
    while (str1[i] != '\0' && str1[i] != '\n') {
        result[i] = str1[i];
        i++;
    }
    int j = 0;
    while (str2[j] != '\0' && str2[j] != '\n') {
        result[i] = str2[j];
        i++;
        j++;
    }
    result[i] = '\0';
}

int StrToInt(const char str[]) { return (int)strtol(str, NULL, 10); }

int DateCmp(const char date1[], const char date2[]) {
    // Parse date1: DD/MM/YYYY HH:MM:SS
    int day1 = (date1[0] - '0') * 10 + (date1[1] - '0');
    int month1 = (date1[3] - '0') * 10 + (date1[4] - '0');
    int year1 = (date1[6] - '0') * 1000 + (date1[7] - '0') * 100 + (date1[8] - '0') * 10 + (date1[9] - '0');
    int hour1 = (date1[11] - '0') * 10 + (date1[12] - '0');
    int min1 = (date1[14] - '0') * 10 + (date1[15] - '0');
    int sec1 = (date1[17] - '0') * 10 + (date1[18] - '0');

    // Parse date2: DD/MM/YYYY HH:MM:SS
    int day2 = (date2[0] - '0') * 10 + (date2[1] - '0');
    int month2 = (date2[3] - '0') * 10 + (date2[4] - '0');
    int year2 = (date2[6] - '0') * 1000 + (date2[7] - '0') * 100 + (date2[8] - '0') * 10 + (date2[9] - '0');
    int hour2 = (date2[11] - '0') * 10 + (date2[12] - '0');
    int min2 = (date2[14] - '0') * 10 + (date2[15] - '0');
    int sec2 = (date2[17] - '0') * 10 + (date2[18] - '0');

    if (year1 != year2)
        return year1 - year2;
    if (month1 != month2)
        return month1 - month2;
    if (day1 != day2)
        return day1 - day2;
    if (hour1 != hour2)
        return hour1 - hour2;
    if (min1 != min2)
        return min1 - min2;
    return sec1 - sec2;
}

unsigned long DateDiff(const char date1[], const char date2[]) {
    // Parse date1: DD-MM-YYYY HH:MM:SS
    int day1 = (date1[0] - '0') * 10 + (date1[1] - '0');
    int month1 = (date1[3] - '0') * 10 + (date1[4] - '0');
    int year1 = (date1[6] - '0') * 1000 + (date1[7] - '0') * 100 + (date1[8] - '0') * 10 + (date1[9] - '0');
    int hour1 = (date1[11] - '0') * 10 + (date1[12] - '0');
    int min1 = (date1[14] - '0') * 10 + (date1[15] - '0');
    int sec1 = (date1[17] - '0') * 10 + (date1[18] - '0');

    // Parse date2: DD-MM-YYYY HH:MM:SS
    int day2 = (date2[0] - '0') * 10 + (date2[1] - '0');
    int month2 = (date2[3] - '0') * 10 + (date2[4] - '0');
    int year2 = (date2[6] - '0') * 1000 + (date2[7] - '0') * 100 + (date2[8] - '0') * 10 + (date2[9] - '0');
    int hour2 = (date2[11] - '0') * 10 + (date2[12] - '0');
    int min2 = (date2[14] - '0') * 10 + (date2[15] - '0');
    int sec2 = (date2[17] - '0') * 10 + (date2[18] - '0');

    // Convert to total seconds (asumsi 1 tahun 365 hari)
    unsigned long totalSec1 = ((unsigned long)year1 * 365 * 24 * 60 * 60) +
                              ((unsigned long)month1 * 30 * 24 * 60 * 60) + ((unsigned long)day1 * 24 * 60 * 60) +
                              ((unsigned long)hour1 * 60 * 60) + ((unsigned long)min1 * 60) + (unsigned long)sec1;

    unsigned long totalSec2 = ((unsigned long)year2 * 365 * 24 * 60 * 60) +
                              ((unsigned long)month2 * 30 * 24 * 60 * 60) + ((unsigned long)day2 * 24 * 60 * 60) +
                              ((unsigned long)hour2 * 60 * 60) + ((unsigned long)min2 * 60) + (unsigned long)sec2;

    if (totalSec1 <= totalSec2)
        return (unsigned long)totalSec2 - totalSec1;
    else
        return (unsigned long)totalSec1 - totalSec2;
}

char ToLower(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + 32;
    }
    return c;
}
