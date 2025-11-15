/* File: mesinkata.h */
/* Definisi Mesin Word: Model Akuisisi Versi I */
#include "main.h"

boolean endWord;
boolean invalidInput;
Word currentWord;
Command currentCmd;
static FILE* pita;
char currentChar;
boolean EOP;

void IgnoreBlanks () {
    while (currentChar == BLANK) {
        ADV (); // if blank (' ') read next char
    }
}

void ClearWord (Word* w) {
    StrClr (w->tabWord);
    w->length = 0;
}

void ClearPita () {
    int c;
    while ((c = getchar ()) != '\n' && c != MARK)
        ; // clear newline
}
void ClearCmd (Command* cmd) {
    StrClr (cmd->cmd);
    for (int i = 0; i < cmd->sumAtt; i++) {
        StrClr (cmd->attribute[i]);
    }
    cmd->sumAtt = 0;
}
void ClosePita () { fclose (pita); }

void START () {
    pita = stdin;
    ADV ();
}

void ADV () { fscanf (pita, "%c", &currentChar); }

void STARTCMD () {
    do {
        ClearCmd (&currentCmd);
        printf (">> ");
        STARTWORD ();
        int position = 0;
        currentCmd.sumAtt = 0;
        while (!endWord) {
            // printf("%d : Posisi\n",position);
            if (position == 0) {
                StrCpy (currentWord.tabWord, currentCmd.cmd);
                // printf("%s : currword\n",currentCmd.cmd);
            } else {
                StrCpy (currentWord.tabWord, currentCmd.attribute[currentCmd.sumAtt]);
                // printf("[DEBUG] current atribute :
                // %s\n",currentCmd.attribute[currentCmd.sumAtt]);
                currentCmd.sumAtt++;
            }
            // printf("%d : Posisi\n",position);
            position++;
            ADVWORD ();
        }
    } while (invalidInput);
}

void STARTLINE () {
    do {
        ClearWord (&currentWord);
        printf ("> ");
        START ();
        endWord = false;
        CopyLine ();
    } while (invalidInput);
}

void STARTWORD () {
    START ();
    IgnoreBlanks ();
    if (currentChar == MARK) {
        invalidInput = false;
        endWord = true;
        ClearPita ();
    } else {
        endWord = false;
        CopyWord ();
    }
}

void ADVWORD () {
    IgnoreBlanks ();
    if (currentChar == MARK) {
        invalidInput = false;
        endWord = true;
        ClearPita ();
    } else {
        endWord = false;
        CopyWord ();
    }
}

void CopyWord () {
    int i = 0;
    ClearWord (&currentWord); // clear isi dari currentWord agar tidak overlap
    while (currentChar != MARK && currentChar != BLANK) {
        currentWord.tabWord[i] = currentChar;
        i++;
        if (currentChar == '\n') {
            printf ("[ERROR] : Input harus diakhiri ';'\n"); // tidak perlu clear
                                                             // pita karena udh
                                                             // bersih (kalau clear
                                                             // lgi bakal error)
            ClearCmd (&currentCmd);
            ClearWord (&currentWord);
            endWord = true;
            invalidInput = true;
            break;
        }
        ADV ();
    }
    if (currentChar == MARK) {
        invalidInput = false;
    }
    currentWord.length = i;
}

void CopyLine () {
    int i = 0;
    ClearWord (&currentWord);
    while (currentChar != MARK) {
        while (currentChar == '\0') // impossible, but just prevent the case
            ADV ();
        currentWord.tabWord[i] = currentChar;
        i++;
        ADV ();
    }
    // remove all spaces and \n before semicolon (;)
    while (currentWord.tabWord[i - 1] == 32 || currentWord.tabWord[i - 1] == '\n') {
        currentWord.tabWord[i - 1] = '\0';
        i--;
    }
    invalidInput = false;
    ClearPita ();
    currentWord.length = i; // spasi dihitung
}
