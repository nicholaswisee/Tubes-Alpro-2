#ifndef __MESIN_H__
#define __MESIN_H__

#define NMax 1000
#define BLANK ' '
#define MARK ';'

typedef struct {
    char tabWord[NMax]; /* container penyimpan kata, indeks yang dipakai
                           [0..NMax-1] */
    int length;
} Word;

typedef struct {
    char cmd[15];
    char attribute[10][15];
    int sumAtt;
} Command;

extern boolean endWord;
extern boolean invalidInput;
extern Word currentWord;
extern Command currentCmd;
// state mesin
extern char currentChar;
extern boolean EOP;

//===== Close Pita =====
void ClosePita();

//===== Flush Pita =====
void ClearPita();

//===== Clear Command =====
void ClearCmd(Command* cmd);

//===== Clear Word ======
void ClearWord(Word* w);

//===== Copy each word from STDIN =====
void CopyWord();

//===== Copy a full line from STDIN =====
void CopyLine();

//===== Initialize pita as STDIN and start reading =====
void START();

//===== Read next char in STDIN =====
void ADV();

//===== REad each char in File.
int ADVFile(FILE *file);

//===== Start Reading File =====
char*** STARTFile(FILE *file);

//===== Ignore Blanks (' ') while reading STDIN
void IgnoreBlanks();

//===== INITIALIZE COMMAND READING =====
void STARTCMD();

//===== INITIALIZE LINE READING
void STARTLINE();

//===== Initialize Word Reading
void STARTWORD();

//===== Read Next Word =====
void ADVWORD();

#endif
