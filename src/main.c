#include "adt/main.h"

int main() {
    // Initialize();
    do {
        STARTCMD();
        // STARTLINE();
        // printf("Line : %s\n",currentWord.tabWord);
        // printf("Line length : %d\n",currentWord.length);
        // printf("Command : %s\n",currentCmd.cmd);
        // PrintLStr(currentCmd.attribute);

        if(StrCmp("quit",currentCmd.cmd) && currentCmd.sumAtt != 0){
            printf("[ERROR] : Tidak terdapat attribut pada perintah ini.\n");
        }
    } while (!StrCmp("quit",currentWord.tabWord) || currentCmd.sumAtt != 0);
    ClosePita();
    return 0;
}