#include "../adt/main.h"


int StrLen(char str[]){
    int i=0;
    while (str[i] != '\n' && str[i] != '\0'){
        i++;
    }
    return i;
}

boolean StrCaseCmp(char str1[], char str2[]){
    if(StrLen(str1) != StrLen(str2)) return false;
    else{
        for(int i = 0; i<StrLen(str1) ; i++){
            if(str1[i] != str2[i]){
                return false;
            }
        }
        return true;
    }
}

boolean StrCmp(char str1[], char str2[]){
    if(StrLen(str1) != StrLen(str2)) return false;
    else{
        for(int i = 0; i<StrLen(str1) ; i++){
            if(str1[i] != str2[i] && abs(str1[i]-str2[i])!= 32){
                return false;
            }
        }
        return true;
    }
}

void StrCpy (char str1[], char str2[]){
    int i=0;
    while (str1[i] != '\0'){
        str2[i] = str1[i];
        i++;
    }
    str2[i] = '\0';
}

void StrClr(char str[]){
    int i=0;
    while(str[i]!='\0'){
        str[i] = '\0';
        i++;
    }
}


void PrintLStr(char lstr[][15]){
    int i=0;
    while(lstr[i][0] != '\0'){
        printf("%s; ",lstr[i]);
        i++;
    }
    printf("\n");
}

void ConcatStr(char str1[], char str2[], char result[]){
    int i = 0;
    while (str1[i] != '\0' && str1[i] != '\n'){
        result[i] = str1[i];
        i++;
    }
    int j = 0;
    while (str2[j] != '\0' && str2[j] != '\n'){
        result[i] = str2[j];
        i++;
        j++;
    }
    result[i] = '\0';
}   

int StrToInt(char str[]){
    return (int) strtol(str,NULL, 10);
}

void ConcatStr(char str1[], char str2[], char result[]){
    int i = 0;
    while (str1[i] != '\0' && str1[i] != '\n'){
        result[i] = str1[i];
        i++;
    }
    int j = 0;
    while (str2[j] != '\0' && str2[j] != '\n'){
        result[i] = str2[j];
        i++;
        j++;
    }
    result[i] = '\0';
}