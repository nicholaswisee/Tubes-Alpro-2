/* File: mesinkarakter.h */
/* Definisi Mesin Karakter */

#include "../adt/main.h"

static FILE *pita ;
char currentChar;    
boolean EOP;  

//===== Initialize word machine =====
void START(){
    pita = stdin; 
    ADV();
}

//===== Read Next Char =====
void ADV(){
    fscanf(pita,"%c",&currentChar);
    // EOP = (currentChar == MARK);
    // if (EOP) {
    //     return;
    // }
}
//===== Clear Pita dan currentWord =====
void ClearPita(){
    int c;
    while ((c = getchar()) != '\n' && c != MARK); // clear newline

}
//===== Close Pita =====
void ClosePita(){
    fclose(pita);
}

