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

void IgnoreBlanks() {
    while (currentChar == BLANK) {
        ADV(); // if blank (' ') read next char
    }
}

void ClearWord(Word* w) {
    StrClr(w->tabWord);
    w->length = 0;
}

void ClearPita() {
    int c;
    while ((c = getchar()) != '\n' && c != MARK)
        ; // clear newline
}
void ClearCmd(Command* cmd) {
    StrClr(cmd->cmd);
    for (int i = 0; i < cmd->sumAtt; i++) {
        StrClr(cmd->attribute[i]);
    }
    cmd->sumAtt = 0;
}
void ClosePita() { fclose(pita); }

void START() {
    pita = stdin;
    ADV();
}

void ADV() { fscanf(pita, "%c", &currentChar); }

int ADVFile(FILE* file) { return fscanf(file, "%c", &currentChar); }

char*** STARTFile(FILE* file) {
    char*** res = malloc(1000 * sizeof(char**));
    for (int i = 0; i < 1000; i++) {
        res[i] = malloc(15 * sizeof(char*));
        for (int j = 0; j < 15; j++) {
            res[i][j] = malloc(1000 * sizeof(char));
            res[i][j][0] = '\0';
        }
    }
    int i = 0, j = 0, k = 0;
    boolean decrypt = false;
    char buffer[1010];
    int idx = 0;
    boolean eof = false;
    while (!eof) {
        idx = 0;
        if (ADVFile(file) == -1)
            break;
        while (currentChar != '\n' && idx < 1009) { // read 1 line
            buffer[idx] = currentChar;
            idx++;
            if (ADVFile(file) == -1) {
                eof = true;
                break;
            }
        }
        buffer[idx] = '\0';

        // Handle CRLF endings so header checks (HASHED/ENCRYPTED) still work
        int cleanLen = StrLen(buffer);
        if (cleanLen > 0 && buffer[cleanLen - 1] == '\r') {
            buffer[cleanLen - 1] = '\0';
        }
        if (eof && idx == 0)
            break;
        if (StrCmp(buffer, "ENCRYPTED") && decrypt != true) {
            decrypt = true;
            continue; // skip "ENCRYPTED" header row
        }
        if (StrCmp(buffer, "HASHED")) {
            hashState = true;
            continue; // skip "hashed" header row
        }
        if (decrypt) {
            StrCpy(Decrypt(buffer), buffer);
        }
        idx = 0;
        while (buffer[idx] != '\0') {
            if (buffer[idx] == '\r') {
                idx++;
                continue;
            }
            if (buffer[idx] == ',') {
                if (i < 1000 && j < 15 && k < 999)
                    res[i][j][k] = '\0';
                k = 0;
                j++;
                idx++;
                continue;
            }
            if (buffer[idx] == '"') {
                idx++; // skip opening quote
                while (buffer[idx] != '"' && buffer[idx] != '\0' && k < 999) {
                    if (i < 1000 && j < 15) {
                        res[i][j][k++] = buffer[idx];
                    }
                    idx++;
                }
                if (buffer[idx] == '"')
                    idx++; // skip closing quote
                continue;
            }
            if (i < 1000 && j < 15 && k < 999) {
                res[i][j][k++] = buffer[idx];
            }
            idx++;
        }
        // Finalize the last field in the line if not already done
        if (i < 1000 && j < 15 && k > 0 && k < 999) {
            res[i][j][k] = '\0';
        }
        if (j > 0 || k > 0) {
            k = 0;
            j = 0;
            i++;
        }
    }
    if (i < 1000) {
        res[i][0][0] = '\0';
    }
    return res;
}
void STARTCMD() {
    do {
        ClearCmd(&currentCmd);
        printf(">> ");
        STARTWORD();
        int position = 0;
        currentCmd.sumAtt = 0;
        while (!endWord) {
            // printf("%d : Posisi\n",position);
            if (position == 0) {
                StrCpy(currentWord.tabWord, currentCmd.cmd);
                // printf("%s : currword\n",currentCmd.cmd);
            } else {
                StrCpy(currentWord.tabWord, currentCmd.attribute[currentCmd.sumAtt]);
                // printf("[DEBUG] current atribute :
                // %s\n",currentCmd.attribute[currentCmd.sumAtt]);
                currentCmd.sumAtt++;
            }
            // printf("%d : Posisi\n",position);
            position++;
            ADVWORD();
        }
    } while (invalidInput);
}

void STARTLINE() {
    do {
        ClearWord(&currentWord);
        printf("> ");
        START();
        endWord = false;
        CopyLine();
    } while (invalidInput || CheckAbuse(currentWord.tabWord));
}

void STARTWORD() {
    START();
    IgnoreBlanks();
    if (currentChar == MARK) {
        invalidInput = false;
        endWord = true;
        ClearPita();
    } else {
        endWord = false;
        CopyWord();
    }
}

void ADVWORD() {
    IgnoreBlanks();
    if (currentChar == MARK) {
        invalidInput = false;
        endWord = true;
        ClearPita();
    } else {
        endWord = false;
        CopyWord();
    }
}

void CopyWord() {
    int i = 0;
    ClearWord(&currentWord); // clear isi dari currentWord agar tidak overlap
    while (currentChar != MARK && currentChar != BLANK) {
        if (currentChar == '\r') { // skip carriage return from CRLF input
            ADV();
            continue;
        }
        currentWord.tabWord[i] = currentChar;
        i++;
        if (currentChar == '\n') {
            PrintError("[ERROR] : Input harus diakhiri ';'\n"); // tidak perlu clear
                                                                // pita karena udh
                                                                // bersih (kalau clear
                                                                // lgi bakal error)
            ClearCmd(&currentCmd);
            ClearWord(&currentWord);
            endWord = true;
            invalidInput = true;
            break;
        }
        ADV();
    }
    if (currentChar == MARK) {
        invalidInput = false;
    }
    currentWord.length = i;
}

void CopyLine() {
    int i = 0;
    ClearWord(&currentWord);
    while (currentChar != MARK) {
        while (currentChar == '\0' || currentChar == '\n') // impossible, but just prevent the case
            ADV();
        if (currentChar == MARK)
            break;
        if (currentChar != '\r') { // skip carriage return from CRLF input
            currentWord.tabWord[i] = currentChar;
            i++;
        }
        ADV();
    }
    // remove all spaces and newline/carriage return before semicolon (;)
    while (i > 0 && (currentWord.tabWord[i - 1] == 32 || currentWord.tabWord[i - 1] == '\n' ||
                     currentWord.tabWord[i - 1] == '\r')) {
        currentWord.tabWord[i - 1] = '\0';
        i--;
    }
    invalidInput = false;
    ClearPita();
    currentWord.length = i; // spasi dihitung
}
