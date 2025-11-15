#include "adt/main.h"

boolean loginStatus = false;

int main() {
    // Initialize();
    if (!loginStatus){
        STARTCMD();
        if (StrCmp("REGISTER", currentCmd.cmd)){
            register_
        } else if (StrCmp("LOGIN", currentCmd.cmd)){
            login_userLogin
        } else{
            printf("[ERROR] : Anda belum melakukan login!")
        }
    } else {
        CreateList(&comments); //initiate List of Comments
        do {
            STARTCMD();
            if (StrCmp("comment",currentCmd.cmd)){
               if(currentCmd.sumAtt != 2)
                    printf("[ERROR] : Hanya terdapat 2 attribut pada perintah ini.\n");
                else
                    MainComments(currentCmd.attribute[0],currentCmd.attribute[1]);
            }
            else if(StrCmp("quit",currentCmd.cmd) ){
                if(currentCmd.sumAtt != 0)
                    printf("[ERROR] : Tidak terdapat attribut pada perintah ini.\n");
            }
        } while (!StrCmp("quit",currentWord.tabWord) || currentCmd.sumAtt != 0);
    }
    ClosePita();
    return 0;
}