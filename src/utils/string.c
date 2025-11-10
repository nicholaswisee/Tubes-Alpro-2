#include "../adt/main.h"


int str_len(char str[]){
    int i=0;
    while (str[i] != '\n' && str[i] != '\0'){
        i++;
    }
    return i;
}

boolean str_cmp(char str1[], char str2[]){
    if(str_len(str1) != str_len(str2)) return false;
    else{
        for(int i = 0; i<str_len(str1) ; i++){
            if(str1[i] != str2[i]){
                return false;
            }
        }
        return true;
    }
}

void str_cpy (char str1[], char str2[]){
    int i=0;
    while (str1[i] != '\0' && str1[i] != '\n'){
        str2[i] = str1[i];
        i++;
    }
    str2[i] = '\0';
}

void str_clr(char str[]){
    int i=0;
    while(str[i]!='\0'){
        str[i] = '\0';
        i++;
    }
}