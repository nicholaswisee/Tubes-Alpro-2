#include "../adt/main.h"

char loadFolder[30];
// Return Char[][][]
char*** ReadFile(char fileName[]) {
    char path[1100];
    snprintf(path, sizeof(path), "%s/%s/%s", configFolder, loadFolder, fileName);
    FILE* file = fopen(path, "r");
    if (!file) {
        PrintError("[ERROR] : Gagal Buka File %s\n", fileName);
        return NULL;
    }
    // return dalam array 2D dengan tiap elemennya berupa String.
    return STARTFile(file);
}

void SaveFile(char*** isi, char fileName[], char mode[]) {
    char path[1100];
    snprintf(path, sizeof(path), "%s/%s/%s", configFolder, loadFolder, fileName);
    FILE* file = fopen(path, "w");
    if (!file) {
        PrintError("[ERROR] : Gagal Buat File %s\n", fileName);
        return;
    }
    // printf("[DEBUG] : SUCC read File\n");
    if (StrCmp(mode, "ON"))
        fprintf(file, "ENCRYPTED\n");
    if (hashState && StrCmp(fileName, "user.csv"))
        fprintf(file, "HASHED\n");
    int i = 0, j = 0;
    while (isi[i] != NULL) {
        char buffer[1010];
        int pos = 0;
        buffer[0] = '\0';
        j = 0;
        while (isi[i][j] != NULL) {
            pos += sprintf(buffer + pos, "%s", isi[i][j]);
            j++;
            if (isi[i][j] != NULL) {
                pos += sprintf(buffer + pos, ",");
            }
        }
        if (StrCmp(mode, "ON")) {
            StrCpy(Encrypt(buffer), buffer);
        }
        fprintf(file, "%s", buffer);
        i++;
        if (isi[i] != NULL)
            fprintf(file, "\n");
        // printf("[DEBUG] : SUCC save 1 row\n");
    }
    fclose(file);
}
void LoadFolder() {
    struct stat info;
    printf("Masukkan nama folder untuk dimuat : ");
    STARTLINE();
    char path[1100];
    snprintf(path, sizeof(path), "%s/%s", configFolder, currentWord.tabWord);
    if (stat(path, &info) == 0 && S_ISDIR(info.st_mode)) {
        PrintSuccess("Folder berhasil dimuat.\n");
        StrCpy(currentWord.tabWord, loadFolder);
    } else {
        PrintError("[ERROR] : Folder tidak ditemukan.\n");
        printf("Apakah anda ingin membuat folder dengan nama \"%s\" [Y/N]\n", currentWord.tabWord);
        char temp[100];
        StrCpy(currentWord.tabWord, temp);
        STARTCMD();
        if (currentCmd.sumAtt > 0) {
            PrintError("[ERROR] : Input tidak valid, mohon masukan Y apabila setuju dan N apabila tidak setuju\n");
        } else {
            if (StrCmp(currentCmd.cmd, "Y") == true) {
                char path[1100];
                snprintf(path, sizeof(path), "%s/%s", configFolder, temp);
#ifdef __MINGW32__
                int status = mkdir(path);
#else
                int status = mkdir(path, 0777);
#endif
                if (status == 0) {
                    StrCpy(temp, loadFolder);
                    PrintSuccess("Folder %s berhasil dibuat.\n", loadFolder);
                    return;
                } else {
                    PrintError("[ERROR] : Folder Gagal Dibuat\n");
                    return;
                }
            } else if (StrCmp(currentCmd.cmd, "N") == true)
                return;
            else {
                PrintError("[ERROR] : Input tidak valid, mohon masukan Y apabila setuju dan N apabila tidak setuju\n");
            }
        }
        return;
    }
}

void LoadSocial() {
    CreateGraph();
    char*** parseResult = ReadFile("social.csv");
    if (parseResult == NULL)
        return;
    int row = 1; // SKIP HEADER
    while (parseResult[row][0][0] != '\0') {
        char* username1 = FindUsernameById(parseResult[row][0]);
        char* username2 = FindUsernameById(parseResult[row][1]);
        if (username1 != NULL && username2 != NULL) {
            User usr1 = FindUserByUsername(username1);
            if (usr1.user_id[0] != '\0') {
                FollowUser(usr1, username2, true);
            }
        }
        row++;
    }
}

void SaveSocial(char mode[]) {
    char*** isi = malloc(1002 * sizeof(char**));
    int row = 0;
    // ===== HEADER =====
    isi[row] = malloc(3 * sizeof(char*));
    isi[row][0] = malloc(8 * sizeof(char));
    StrCpy("user_id", isi[row][0]);
    isi[row][1] = malloc(20 * sizeof(char));
    StrCpy("following_id", isi[row][1]);
    isi[row][2] = NULL;
    row++;

    for (int i = 0; i < socList.userCount; i++) {
        Address currAddr = socList.follow[i].head;
        while (currAddr != NULL) {
            UserAddress usrAddr = (UserAddress)currAddr->info;
            isi[row] = malloc(3 * sizeof(char*));
            isi[row][0] = malloc(8 * sizeof(char));
            StrCpy(socList.userId[i], isi[row][0]);
            isi[row][1] = malloc(8 * sizeof(char));
            StrCpy(usrAddr->value.user_id, isi[row][1]);
            isi[row][2] = NULL;
            currAddr = currAddr->next;
            row++;
        }
    }
    isi[row] = NULL;
    SaveFile(isi, "social.csv", mode);
}
void LoadUser() {
    char*** parseResult = ReadFile("user.csv");
    if (parseResult == NULL)
        return;
    int row = 1; // SKIP HEADER
    while (parseResult[row][0][0] != '\0') {
        User* usr = malloc(sizeof(User));
        StrCpy(parseResult[row][0], usr->user_id);
        StrCpy(parseResult[row][1], usr->username);
        StrCpy(parseResult[row][2], usr->password);
        usr->karma = StrToInt(parseResult[row][3]);
        StrCpy(parseResult[row][4], usr->created_at);
        CreateUserToUserList(&userList, *usr);
        // printf("[DEBUG] : Username in file : %s\n",parseResult[row][1]);
        row++;
    }
}

void SaveUser(char mode[], boolean doHash) {
    char*** isi = malloc(1002 * sizeof(char**));
    int row = 0;
    // ===== HEADER =====
    isi[row] = malloc(6 * sizeof(char*));
    isi[row][0] = malloc(8 * sizeof(char));
    StrCpy("user_id", isi[row][0]);
    isi[row][1] = malloc(256 * sizeof(char));
    StrCpy("username", isi[row][1]);
    isi[row][2] = malloc(20 * sizeof(char));
    StrCpy("password", isi[row][2]);
    isi[row][3] = malloc(25 * sizeof(char));
    StrCpy("karma", isi[row][3]);
    isi[row][4] = malloc(20 * sizeof(char));
    StrCpy("created_at", isi[row][4]);
    isi[row][5] = NULL;
    row++;

    UserAddress curr = userList.head;
    while (curr != NULL) {
        isi[row] = malloc(6 * sizeof(char*));

        isi[row][0] = malloc(8 * sizeof(char));
        StrCpy(curr->value.user_id, isi[row][0]);
        isi[row][1] = malloc(256 * sizeof(char));
        StrCpy(curr->value.username, isi[row][1]);
        isi[row][2] = malloc(20 * sizeof(char));
        if (doHash)
            StrCpy(Hashing(curr->value.password, curr->value.username), isi[row][2]);
        else
            StrCpy(curr->value.password, isi[row][2]);
        isi[row][3] = malloc(20 * sizeof(char));
        sprintf(isi[row][3], "%d", curr->value.karma);
        isi[row][4] = malloc(20 * sizeof(char));
        StrCpy(curr->value.created_at, isi[row][4]);
        curr = curr->next;

        isi[row][5] = NULL;
        row++;
    }
    isi[row] = NULL;
    SaveFile(isi, "user.csv", mode);
}

void LoadComment() {
    char*** parseResult = ReadFile("comment.csv");
    if (parseResult == NULL)
        return;
    int row = 1; // SKIP HEADER
    while (parseResult[row][0][0] != '\0') {
        Comment* cmt = malloc(sizeof(Comment));
        if (cmt == NULL) {
            row++;
            continue;
        }
        cmt->commentId = StrToInt(parseResult[row][0]);
        StrCpy(parseResult[row][1], cmt->postId);
        StrCpy(parseResult[row][2], cmt->authorId);
        cmt->parentCommentId = StrToInt(parseResult[row][3]);
        // printf("%s\n",parseResult[row][0]);
        // printf("%s\n",parseResult[row][3]);
        StrCpy(parseResult[row][4], cmt->contents);
        cmt->upVotes = StrToInt(parseResult[row][5]);
        cmt->downVotes = StrToInt(parseResult[row][6]);

        AddCommentFile(cmt);
        row++;
    }
}
void SaveComment(char mode[]) {
    char*** isi = malloc(1002 * sizeof(char**)); // 1000 row + 1 header + 1 mark
    int row = 0;

    // ===== HEADER =====
    isi[row] = malloc(8 * sizeof(char*));
    isi[row][0] = malloc(20 * sizeof(char));
    StrCpy("comment_id", isi[row][0]);
    isi[row][1] = malloc(20 * sizeof(char));
    StrCpy("post_id", isi[row][1]);
    isi[row][2] = malloc(20 * sizeof(char));
    StrCpy("author_id", isi[row][2]);
    isi[row][3] = malloc(25 * sizeof(char));
    StrCpy("parent_comment_id", isi[row][3]);
    isi[row][4] = malloc(20 * sizeof(char));
    StrCpy("content", isi[row][4]);
    isi[row][5] = malloc(20 * sizeof(char));
    StrCpy("upvotes", isi[row][5]);
    isi[row][6] = malloc(20 * sizeof(char));
    StrCpy("downvotes", isi[row][6]);
    isi[row][7] = NULL;
    row++;

    Address currList = comments.head;
    TreeAddress currCmtAddr;
    int id = 1; // cari comment mulai dari id = 1
    if (currList == NULL)
        currCmtAddr = NULL;
    else
        currCmtAddr = getCommentAddr(currList, id);
    while (currCmtAddr != NULL) {
        Comment* cmt = (Comment*)currCmtAddr->info;
        isi[row] = malloc(
            8 *
            sizeof(char*)); // alokasi 7+1 kolom untuk tiap baris (ingat selalu lebihin 1 sebagai mark pada saat save)
        isi[row][0] = malloc(20 * sizeof(char));
        sprintf(isi[row][0], "%d", cmt->commentId);
        isi[row][1] = malloc(20 * sizeof(char));
        StrCpy(cmt->postId, isi[row][1]);
        isi[row][2] = malloc(20 * sizeof(char));
        StrCpy(cmt->authorId, isi[row][2]);
        isi[row][3] = malloc(20 * sizeof(char));
        sprintf(isi[row][3], "%d", cmt->parentCommentId);
        isi[row][4] = malloc(1003 * sizeof(char));
        sprintf(isi[row][4], "\"%s\"", cmt->contents);
        isi[row][5] = malloc(20 * sizeof(char));
        sprintf(isi[row][5], "%d", cmt->upVotes);
        isi[row][6] = malloc(20 * sizeof(char));
        sprintf(isi[row][6], "%d", cmt->downVotes);
        isi[row][7] = NULL; // sebagai MARK habis;
        row++;
        id++;
        currCmtAddr = getCommentAddr(currList, id); // cari ID selanjutnya
        Address templist = currList->next;
        while (currCmtAddr == NULL && templist != NULL) {
            currCmtAddr = getCommentAddr(templist, id);
            templist = templist->next;
        }
    }
    isi[row] = NULL; // sebagai MARK untuk row terakhir
    SaveFile(isi, "comment.csv", mode);
}
void LoadPost() {
    char*** parseResult = ReadFile("post.csv");
    if (parseResult == NULL)
        return;
    int row = 1;
    while (parseResult[row][0][0] != '\0') {
        Post* p = (Post*)malloc(sizeof(Post));
        StrNCpy(parseResult[row][0], p->postId, sizeof(p->postId));
        StrNCpy(parseResult[row][1], p->subgrodditId, sizeof(p->subgrodditId));
        StrNCpy(parseResult[row][2], p->authorId, sizeof(p->authorId));
        StrNCpy(parseResult[row][3], p->title, sizeof(p->title));
        StrNCpy(parseResult[row][4], p->content, sizeof(p->content));
        StrNCpy(parseResult[row][5], p->createdAt, sizeof(p->createdAt));
        p->upVotes = StrToInt(parseResult[row][6]);
        p->downVotes = StrToInt(parseResult[row][7]);
        InsertPost(p);
        row++;
    }
}

void SavePost(char mode[]) {
    char*** isi = malloc(1002 * sizeof(char**)); // 1000 row + 1 header + 1 mark
    int row = 0;

    // ===== HEADER =====
    isi[row] = malloc(9 * sizeof(char*));
    isi[row][0] = malloc(20 * sizeof(char));
    StrCpy("post_id", isi[row][0]);
    isi[row][1] = malloc(20 * sizeof(char));
    StrCpy("subgroddit_id", isi[row][1]);
    isi[row][2] = malloc(20 * sizeof(char));
    StrCpy("author_id", isi[row][2]);
    isi[row][3] = malloc(20 * sizeof(char));
    StrCpy("title", isi[row][3]);
    isi[row][4] = malloc(20 * sizeof(char));
    StrCpy("content", isi[row][4]);
    isi[row][5] = malloc(20 * sizeof(char));
    StrCpy("created_at", isi[row][5]);
    isi[row][6] = malloc(20 * sizeof(char));
    StrCpy("upvotes", isi[row][6]);
    isi[row][7] = malloc(20 * sizeof(char));
    StrCpy("downvotes", isi[row][7]);
    isi[row][8] = NULL;
    row++;

    Address current = posts.head;
    while (current != NULL) {
        Post* post = (Post*)current->info;

        isi[row] = malloc(9 * sizeof(char*));

        isi[row][0] = malloc(sizeof(post->postId));
        StrCpy(post->postId, isi[row][0]);
        isi[row][1] = malloc(sizeof(post->subgrodditId));
        StrCpy(post->subgrodditId, isi[row][1]);
        isi[row][2] = malloc(sizeof(post->authorId));
        StrCpy(post->authorId, isi[row][2]);
        isi[row][3] = malloc((sizeof(post->title) + 3) * sizeof(char));
        sprintf(isi[row][3], "\"%s\"", post->title);
        isi[row][4] = malloc((sizeof(post->content) + 3) * sizeof(char));
        sprintf(isi[row][4], "\"%s\"", post->content);
        isi[row][5] = malloc(sizeof(post->createdAt));
        StrCpy(post->createdAt, isi[row][5]);
        isi[row][6] = malloc(20 * sizeof(char));
        sprintf(isi[row][6], "%d", post->upVotes);
        isi[row][7] = malloc(20 * sizeof(char));
        sprintf(isi[row][7], "%d", post->downVotes);
        isi[row][8] = NULL;

        row++;
        current = current->next;
    }

    isi[row] = NULL;
    SaveFile(isi, "post.csv", mode);
}

void LoadVote() {
    char*** parseResult = ReadFile("voting.csv");
    if (parseResult == NULL)
        return;
    int row = 1;
    while (parseResult[row][0][0] != '\0') {
        Vote* v = (Vote*)malloc(sizeof(Vote));
        StrNCpy(parseResult[row][0], v->userId, sizeof(v->userId));
        StrNCpy(parseResult[row][1], v->targetType, sizeof(v->targetType));
        StrNCpy(parseResult[row][2], v->targetId, sizeof(v->targetId));
        if (StrCmp(parseResult[row][3], "UPVOTE")) {
            v->voteType = 1;
        } else {
            v->voteType = -1;
        }
        InsertVote(v);
        row++;
    }
}

void SaveVote(char mode[]) {
    char*** isi = malloc(1002 * sizeof(char**)); // 1000 row + 1 header + 1 mark
    int row = 0;

    // ===== HEADER =====
    isi[row] = malloc(5 * sizeof(char*));
    isi[row][0] = malloc(20 * sizeof(char));
    StrCpy("user_id", isi[row][0]);
    isi[row][1] = malloc(20 * sizeof(char));
    StrCpy("target_type", isi[row][1]);
    isi[row][2] = malloc(20 * sizeof(char));
    StrCpy("target_id", isi[row][2]);
    isi[row][3] = malloc(20 * sizeof(char));
    StrCpy("vote_type", isi[row][3]);
    isi[row][4] = NULL;
    row++;

    Address current = votes.head;

    while (current != NULL) {
        Vote* vote = (Vote*)current->info;
        isi[row] = malloc(5 * sizeof(char*));
        isi[row][0] = malloc(sizeof(vote->userId));
        StrCpy(vote->userId, isi[row][0]);
        isi[row][1] = malloc(sizeof(vote->targetType));
        StrCpy(vote->targetType, isi[row][1]);
        isi[row][2] = malloc(sizeof(vote->targetId));
        StrCpy(vote->targetId, isi[row][2]);
        isi[row][3] = malloc(10 * sizeof(char));
        if (vote->voteType == 1) {
            StrCpy("UPVOTE", isi[row][3]);
        } else {
            StrCpy("DOWNVOTE", isi[row][3]);
        }
        isi[row][4] = NULL;
        row++;
        current = current->next;
    }
    isi[row] = NULL; // sebagai MARK untuk row terakhir
    SaveFile(isi, "voting.csv", mode);
}

void LoadSubgroddit() {
    char*** parseResult = ReadFile("subgroddit.csv");
    if (parseResult == NULL) {
        return;
    }
    int row = 1;
    while (parseResult[row][0][0] != '\0') {
        Subgroddit* s = (Subgroddit*)malloc(sizeof(Subgroddit));
        StrNCpy(parseResult[row][0], s->subgrodditId, sizeof(s->subgrodditId));
        StrNCpy(parseResult[row][1], s->name, sizeof(s->name));
        CreateList(&s->posts);
        InsertSubgroddit(s);
        row++;
    }
}

void SaveSubgroddit(char mode[]) {
    char*** isi = malloc(1002 * sizeof(char**)); // 1000 row + 1 header + 1 mark
    int row = 0;

    // ===== HEADER =====
    isi[row] = malloc(3 * sizeof(char*));
    isi[row][0] = malloc(20 * sizeof(char));
    StrCpy("subgroddit_id", isi[row][0]);
    isi[row][1] = malloc(60 * sizeof(char));
    StrCpy("name", isi[row][1]);
    isi[row][2] = NULL;
    row++;

    Address current = subgroddits.head;
    while (current != NULL) {
        Subgroddit* s = (Subgroddit*)current->info;
        isi[row] = malloc(3 * sizeof(char*));
        isi[row][0] = malloc(sizeof(s->subgrodditId));
        StrCpy(s->subgrodditId, isi[row][0]);
        isi[row][1] = malloc(sizeof(s->name));
        StrCpy(s->name, isi[row][1]);
        isi[row][2] = NULL;
        row++;
        current = current->next;
    }

    isi[row] = NULL;
    SaveFile(isi, "subgroddit.csv", mode);
}

void SaveAll() {
    LoadFolder();
    boolean doHash = false;
    if (hashState == false) {
        printf("Apakah anda ingin Hashing Password sebelum di save? [Y/N]\n");
        STARTLINE();
        if (StrCmp(currentWord.tabWord, "Y")) {
            hashState = true;
            doHash = true;
        }
    }
    printf("Apakah anda ingin meng-Encrypt data sebelum di save? [Y/N]\n");
    STARTLINE();
    char mode[10] = "";
    if (StrCmp(currentWord.tabWord, "Y")) {
        StrCpy("ON", mode);
    }
    currentKey = fileKey.head;
    // WARNING : DO NOT MODIFY THE SEQUENCE (Load & Save must have the same Seq)
    SaveUser(mode, doHash);
    SaveVote(mode);
    SavePost(mode);
    SaveComment(mode);
    SaveSocial(mode);
    SaveSubgroddit(mode);
}

void LoadAll() {
    CreateKey();
    currentKey = fileKey.head;
    hashState = false;
    // WARNING : DO NOT MODIFY THE SEQUENCE (Load & Save must have the same Seq)
    LoadUser();
    LoadVote();
    LoadPost();
    LoadComment();
    LoadSocial();
    LoadSubgroddit();
    LoadAbusive();
}
