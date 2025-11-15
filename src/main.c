#include "adt/main.h"

// boolean loginStatus = false;

int main() {
    printf("Selamat datang di Groddit!\n");
    // Initialize();
    while (1) {
        STARTCMD();
        if (StrCmp("REGISTER", currentCmd.cmd)) {
            register_userRegister();
        } else if (StrCmp("LOGIN", currentCmd.cmd)) {
            login_userLogin();
        } else if (StrCmp("QUIT", currentCmd.cmd)) {
            printf("Anda telah keluar dari program Groddit.\n");
            break;
        } else if (!loginStatus) {
            printf("[ERROR]: Anda belum melakukan login!\n");
        } else { /* loginStatus = true */
            if (StrCmp("LOGOUT", currentCmd.cmd)) {
                logout_userLogout();
            } 
            else if (StrCmp("COMMENT", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 2) 
                    printf("[ERROR]: Hanya terdapat 2 attribut pada perintah ini.\n");
                else 
                    MainComments(currentCmd.attribute[0], currentCmd.attribute[1]);
            }
            else if (StrCmp("DELETE",currentCmd.cmd)){
                if(currentCmd.sumAtt != 2)
                    printf("[ERROR] : terdapat hanya 2 attribut pada perintah ini.\n");
                else
                    DeleteComment(currentCmd.attribute[0],currentCmd.attribute[1]);
            }
            else {
                printf("[ERROR]: Perintah tidak dikenali!\n");
            }
        }
    }
    ClosePita();
    return 0;
}
