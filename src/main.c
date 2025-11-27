#include "adt/main.h"

// boolean loginStatus = false;

int main() {
    printf("Selamat datang di Groddit!\n");
    while(configFolder[0] = '\0'){
        Initialize();
    }
    while(1){
        STARTCMD();
        if(StrCmp("LOAD",currentCmd.cmd)){
            if(currentCmd.sumAtt != 0)
                printf("[ERROR]: Tidak terdapat attribut pada perintah ini.\n");
            else{
                LoadFolder();
                if(loadFolder[0] != '\0'){
                    LoadFileComment();
                    LoadPost();
                    LoadVote();
                    break;
                }
            }
        }
        else if(StrCmp("NEW",currentCmd.cmd))
            break;
        else{
            printf("Silahkan gunakan salah satu perintah berikut:\n");
            printf("  - LOAD <folder> : Memuat data dari folder konfigurasi\n");
            printf("  - NEW           : Memulai dengan data baru\n");
        }
    }
    while (1) {
        STARTCMD();
        if (StrCmp("REGISTER", currentCmd.cmd)) {
            UserRegister();
        } else if (StrCmp("LOGIN", currentCmd.cmd)) {
            UserLogin();
        } else if (StrCmp("QUIT", currentCmd.cmd)) {
            printf("Anda telah keluar dari program Groddit.\n");
            break;
        }
        else if(StrCmp("SAVE",currentCmd.cmd)){
            if(currentCmd.sumAtt != 0)
                printf("[ERROR]: Tidak terdapat attribut pada perintah ini.\n");
            else
                SaveAll();
        }
        else if (!loginStatus) {
            printf("[ERROR]: Anda belum melakukan login!\n");
        }
        else { /* loginStatus = true */
            if (StrCmp("LOGOUT", currentCmd.cmd)) {
                UserLogout();
            } else if (StrCmp("COMMENT", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 2)
                    printf("[ERROR]: Hanya terdapat 2 attribut pada perintah ini.\n");
                else
                    AddComment(currentCmd.attribute[0], currentCmd.attribute[1]);
            } else if (StrCmp("DELETE", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 2)
                    printf("[ERROR] : terdapat hanya 2 attribut pada perintah ini.\n");
                else
                    DeleteComment(currentCmd.attribute[0], currentCmd.attribute[1]);
            } else if (StrCmp("POST", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 0)
                    printf("[ERROR] : tidak terdapat attribut pada perintah ini.\n");
                else
                    InputPost();
            } else if (StrCmp("VIEW_POST", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    printf("[ERROR] : terdapat hanya 1 attribut pada perintah ini.\n");
                else
                    ViewPost(currentCmd.attribute[0]);
            } else if (StrCmp("DELETE_POST", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    printf("[ERROR] : terdapat hanya 1 attribut pada perintah ini.\n");
                else
                    DeletePost(currentCmd.attribute[0]);
            } else if (StrCmp("UPVOTE_POST", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    printf("[ERROR] : terdapat hanya 1 attribut pada perintah ini.\n");
                else
                    UpVote("POST", currentCmd.attribute[0], currentCmd.attribute[0]);
            } else if (StrCmp("DOWNVOTE_POST", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    printf("[ERROR] : terdapat hanya 1 attribut pada perintah ini.\n");
                else
                    DownVote("POST", currentCmd.attribute[0], currentCmd.attribute[0]);
            } else if (StrCmp("UNDO_VOTE_POST", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    printf("[ERROR] : terdapat hanya 1 attribut pada perintah ini.\n");
                else
                    UndoVote("POST", currentCmd.attribute[0], currentCmd.attribute[0]);
            } else if (StrCmp("UPVOTE_COMMENT", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 2)
                    printf("[ERROR] : terdapat hanya 2 attribut pada perintah ini.\n");
                else
                    UpVote("COMMENT", currentCmd.attribute[0], currentCmd.attribute[1]);
            } else if (StrCmp("DOWNVOTE_COMMENT", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 2)
                    printf("[ERROR] : terdapat hanya 2 attribut pada perintah ini.\n");
                else
                    DownVote("COMMENT", currentCmd.attribute[0], currentCmd.attribute[1]);
            } else if (StrCmp("UNDO_VOTE_COMMENT", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 2)
                    printf("[ERROR] : terdapat hanya 2 attribut pada perintah ini.\n");
                else
                    UndoVote("COMMENT", currentCmd.attribute[0], currentCmd.attribute[1]);
            }

            else {
                printf("[ERROR]: Perintah tidak dikenali!\n");
            }
        }
    }
    ClosePita();
    return 0;
}
