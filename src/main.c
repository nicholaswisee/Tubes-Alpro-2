#include "adt/main.h"

int main() {
    // Initialize();
    CreateList(&comments); //initiate List of Comments
    do {
        STARTCMD();
        if (StrCmp("comment",currentCmd.cmd)){
           if(currentCmd.sumAtt != 2)
                printf("[ERROR] : terdapat hanya 2 attribut pada perintah ini.\n");
            else
                AddComment(currentCmd.attribute[0],currentCmd.attribute[1]);
        }
        else if(StrCmp("delete",currentCmd.cmd)){
            if(currentCmd.sumAtt != 2)
                printf("[ERROR] : terdapat hanya 2 attribut pada perintah ini.\n");
            else
                DeleteComment(currentCmd.attribute[0],currentCmd.attribute[1]);
        }
        else if(StrCmp("quit",currentCmd.cmd) ){
            if(currentCmd.sumAtt != 0)
                printf("[ERROR] : Tidak terdapat attribut pada perintah ini.\n");
        }
    } while (!StrCmp("quit",currentWord.tabWord) || currentCmd.sumAtt != 0);
    ClosePita();
    return 0;
}