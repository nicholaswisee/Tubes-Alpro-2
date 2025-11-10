#ifndef STRING_H
#define STRING_H


//===== COUNT THE LENGTH OF A STRING =====
int str_len (char str[]);

//===== COMPARE 2 STRING (CASE SENSITIVE) =====
boolean str_cmp (char str1[], char str2[]);

//===== COPY STR1 TO STR2 =====
void str_cpy(char str1[], char str2[]);

//===== CLEAR STRING =====
void str_clr(char str[]);
#endif