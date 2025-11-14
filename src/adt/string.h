#ifndef STRING_H
#define STRING_H


//===== COUNT THE LENGTH OF A STRING =====
int StrLen (char str[]);

//===== COMPARE 2 STRING (CASE SENSITIVE) =====
boolean StrCaseCmp (char str1[], char str2[]);

//===== Compare 2 String (Case InSensitive) =====
boolean StrCmp(char str1[], char str2[]);

//===== COPY STR1 TO STR2 =====
void StrCpy(char str1[], char str2[]);

//===== CLEAR STRING =====
void StrClr(char str[]);

//===== Print List of String =====
void PrintLStr(char lstr[][15]);

//===== Concat String =====
void ConcatStr(char str1[], char str2[], char result[]);

//===== Convert str to int =====
int StrToInt(char str[]);

//===== Concat String =====
void ConcatStr(char str1[], char str2[], char result[]);

#endif