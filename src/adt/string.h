#ifndef STRING_H
#define STRING_H

//===== COUNT THE LENGTH OF A STRING =====
int StrLen(const char str[]);

//===== COMPARE 2 STRING (CASE SENSITIVE) =====
boolean StrCaseCmp(const char str1[], const char str2[]);

//===== Compare 2 String (Case InSensitive) =====
boolean StrCmp(const char str1[], const char str2[]);

//===== COPY STR1 TO STR2 =====
void StrCpy(const char str1[], char str2[]);

// Copy str1 to str2 with specific size
void StrNCpy(const char* str1, char* str2, int size);

//===== CLEAR STRING =====
void StrClr(char str[]);

//===== Print List of String =====
void PrintLStr(char** lstr);

//===== Concat String =====
void ConcatStr(char str1[], char str2[], char result[]);

//===== Convert str to int =====
int StrToInt(const char str[]);

// Returns negative if date1 < date2, 0 if equal, positive if date1 > date2
int DateCmp(const char date1[], const char date2[]);

// Returns the absolute difference in seconds between two dates
unsigned long DateDiff(const char date1[], const char date2[]);

//===== Convert character to lowercase =====
char ToLower(char c);

#endif
