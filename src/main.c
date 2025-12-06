#include "adt/main.h"

// boolean loginStatus = false;

int main() {
    boolean loadState = false;
    //=======================================================================================
    //                         INITIALIZE
    //=======================================================================================
    while (configFolder[0] == '\0') {
        showJudul();
        Initialize();
    }

    //=======================================================================================
    //                         MAIN
    //=======================================================================================
    while (1) {
        STARTCMD();
        //=======================================================================================
        //                         LOAD
        //=======================================================================================
        if (StrCmp("LOAD", currentCmd.cmd)) {
            if (currentCmd.sumAtt != 0)
                PrintError("[ERROR]: Tidak terdapat attribut pada perintah ini.\n");
            else {
                LoadFolder();
                if (loadFolder[0] != '\0') {
                    LoadAll();
                    loadState = true;
                    PrintSuccess("LOAD berhasil, silahkan LOGIN atau REGISTER untuk memulai.\n");
                }
            }
        } else if (StrCmp("NEW", currentCmd.cmd)) {
            CreateKey();
            loadState = true;
            PrintSuccess("State NEW berhasil dijalankan.\n");
        } else if (loadState == false) {
            PrintError("Silahkan LOAD terlebih dahulu.\n");
            printf("Gunakan salah satu perintah berikut:\n");
            printf("  - LOAD <folder> : Memuat data dari folder konfigurasi\n");
            printf("  - NEW           : Memulai dengan data baru\n");
            continue;
        }
        //=======================================================================================
        //                   REGISTER & LOGIN & SAVE & QUIT
        //=======================================================================================
        else if (StrCmp("REGISTER", currentCmd.cmd)) {
            UserRegister();
        } else if (StrCmp("LOGIN", currentCmd.cmd)) {
            UserLogin();
        } else if (StrCmp("QUIT", currentCmd.cmd)) {
            showEnding();
            printf("Anda telah keluar dari program Blueddit.\n");
            break;
        } else if (StrCmp("HELP", currentCmd.cmd)) {
            ShowMenu();
        } else if (StrCmp("SAVE", currentCmd.cmd)) {
            if (currentCmd.sumAtt != 0)
                PrintError("[ERROR]: Tidak terdapat attribut pada perintah ini.\n");
            else
                SaveAll();
        } else if (!loginStatus) {
            PrintError("[ERROR]: Anda belum melakukan login!\n");
            //---------------------------------------------------------------------------------------
            //                        LOGIN TRUE SECTION
            //---------------------------------------------------------------------------------------
        } else {
            //=======================================================================================
            //                         COMMENTS
            //=======================================================================================
            if (StrCmp("COMMENT", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 2)
                    PrintError("[ERROR]: Hanya terdapat 2 attribut pada perintah ini.\n");
                else
                    AddComment(currentCmd.attribute[0], currentCmd.attribute[1]);
            } else if (StrCmp("DELETE_COMMENT", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 2)
                    PrintError("[ERROR] : terdapat 2 attribut pada perintah ini.\n");
                else
                    DeleteComment(currentCmd.attribute[0], currentCmd.attribute[1]);
                //=======================================================================================
                //                         POST
                //=======================================================================================
            } else if (StrCmp("POST", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 0)
                    PrintError("[ERROR] : tidak terdapat attribut pada perintah ini.\n");
                else
                    InputPost();
            } else if (StrCmp("VIEW_POST", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    PrintError("[ERROR] : terdapat 1 attribut pada perintah ini.\n");
                else
                    ViewPost(currentCmd.attribute[0]);
            } else if (StrCmp("DELETE_POST", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    PrintError("[ERROR] : terdapat 1 attribut pada perintah ini.\n");
                else
                    DeletePost(currentCmd.attribute[0]);
                //=======================================================================================
                //                         VOTING
                //=======================================================================================
            } else if (StrCmp("UPVOTE_POST", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    PrintError("[ERROR] : terdapat 1 attribut pada perintah ini.\n");
                else
                    UpVote("POST", currentCmd.attribute[0], currentCmd.attribute[0]);
            } else if (StrCmp("DOWNVOTE_POST", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    PrintError("[ERROR] : terdapat 1 attribut pada perintah ini.\n");
                else
                    DownVote("POST", currentCmd.attribute[0], currentCmd.attribute[0]);
            } else if (StrCmp("UNDO_VOTE_POST", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    PrintError("[ERROR] : terdapat 1 attribut pada perintah ini.\n");
                else
                    UndoVote("POST", currentCmd.attribute[0], currentCmd.attribute[0]);
            } else if (StrCmp("UPVOTE_COMMENT", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 2)
                    PrintError("[ERROR] : terdapat 2 attribut pada perintah ini.\n");
                else
                    UpVote("COMMENT", currentCmd.attribute[0], currentCmd.attribute[1]);
            } else if (StrCmp("DOWNVOTE_COMMENT", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 2)
                    PrintError("[ERROR] : terdapat 2 attribut pada perintah ini.\n");
                else
                    DownVote("COMMENT", currentCmd.attribute[0], currentCmd.attribute[1]);
            } else if (StrCmp("UNDO_VOTE_COMMENT", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 2)
                    PrintError("[ERROR] : terdapat 2 attribut pada perintah ini.\n");
                else
                    UndoVote("COMMENT", currentCmd.attribute[0], currentCmd.attribute[1]);
            } else if (StrCmp("SHOW_FEED", currentCmd.cmd)) {
                if (currentCmd.sumAtt > 2)
                    PrintError("[ERROR] : terdapat 2 attribut pada perintah ini.\n");
                else
                    ShowFeed(currentCmd.attribute[0], currentCmd.attribute[1]);
                //=======================================================================================
                //                         SOCIAL
                //=======================================================================================
            } else if (StrCmp("FOLLOW", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    PrintError("[ERROR] : terdapat 1 attribut pada perintah ini.\n");
                else
                    FollowUser(currentUser, currentCmd.attribute[0], false);
            } else if (StrCmp("UNFOLLOW", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    PrintError("[ERROR] : terdapat 1 attribut pada perintah ini.\n");
                else
                    UnFollowUser(currentCmd.attribute[0]);
            } else if (StrCmp("FOLLOWERS", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    PrintError("[ERROR] : terdapat 1 attribut pada perintah ini.\n");
                else
                    PrintFollowers(currentCmd.attribute[0]);
            } else if (StrCmp("FOLLOWING", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    PrintError("[ERROR] : terdapat 1 attribut pada perintah ini.\n");
                else
                    PrintFollowing(currentCmd.attribute[0]);
            } else if (StrCmp("FRIEND_RECOMMENDATION", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 0)
                    PrintError("[ERROR] : tidak terdapat attribut pada perintah ini.\n");
                else {
                    ShowFriendRecommendation();
                }
                //=======================================================================================
                //                         PROFILE
                //=======================================================================================
            } else if (StrCmp("PROFILE", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    PrintError("[ERROR] : terdapat 1 attribut pada perintah ini.\n");
                else {
                    ProfileInfo info;
                    if (CreateProfileInfo(&info, currentCmd.attribute[0])) {
                        PrintProfile(&info);
                    }
                }
                //=======================================================================================
                //                         SUBGRODDIT
                //=======================================================================================
            } else if (StrCmp("CREATE_SUBGRODDIT", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1)
                    PrintError("[ERROR] : terdapat 1 attribut pada perintah ini.\n");
                else {
                    CreateSubgrodditCommand(currentCmd.attribute[0]);
                }
            } else if (StrCmp("VIEW_SUBGRODDIT", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 3) {
                    PrintError("[ERROR] : terdapat 3 attribut pada perintah ini.\n");
                } else {
                    ViewSubgroddit(currentCmd.attribute[0], currentCmd.attribute[1], currentCmd.attribute[2]);
                }
                //=======================================================================================
                //                         SEARCH
                //=======================================================================================
            } else if (StrCmp("SEARCH_USER", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1) {
                    PrintError("[ERROR] : terdapat 1 attribut pada perintah ini.\n");
                } else {
                    SearchUser(currentCmd.attribute[0]);
                }
            } else if (StrCmp("SEARCH_POST", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1) {
                    PrintError("[ERROR] : terdapat 1 attribut pada perintah ini.\n");
                } else {
                    SearchPost(currentCmd.attribute[0]);
                }
            } else if (StrCmp("SEARCH_SUBGRODDIT", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 1) {
                    PrintError("[ERROR] : terdapat 1 attribut pada perintah ini.\n");
                } else {
                    SearchSubgroddit(currentCmd.attribute[0]);
                }
                //=======================================================================================
                //                         BONUS
                //=======================================================================================
            } else if (StrCmp("TRENDING", currentCmd.cmd)) {
                if (currentCmd.sumAtt != 3) {
                    PrintError("[ERROR] : terdapat 3 attribut pada perintah ini.\n");
                } else {
                    ShowTrending(currentCmd.attribute[0], currentCmd.attribute[1], currentCmd.attribute[2]);
                }
                //=======================================================================================
                //                         OTHERS
                //=======================================================================================
            } else if (StrCmp("LOGOUT", currentCmd.cmd)) {
                UserLogout();
            } else {
                PrintError("[ERROR]: Perintah tidak dikenali!\n");
            }
        }
    }
    ClosePita();
    return 0;
}
