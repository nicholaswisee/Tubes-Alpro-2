#include "../adt/main.h"

char loadFolder[30];
// Return Char[][][]
char*** ReadFile(char fileName[]) {
    char path[100];
    snprintf(path, sizeof(path), "%s/%s/%s", configFolder, loadFolder, fileName);
    FILE* file = fopen(path, "r");
    if (!file) {
        printf("[ERROR] : Gagal Buka File %s\n", fileName);
        return NULL;
    }
    // return dalam array 2D dengan tiap elemennya berupa String.
    return STARTFile(file);
}

void SaveFile(char*** isi, char fileName[]) {
    char path[100];
    snprintf(path, sizeof(path), "%s/%s/%s", configFolder, loadFolder, fileName);
    FILE* file = fopen(path, "w");
    if (!file) {
        printf("[ERROR] : Gagal Buat File %s\n", fileName);
        return;
    }
    int i = 0, j = 0;
    while (isi[i][0][0] != '\0') {
        j = 0;
        while (isi[i][j][0] != '\0') {
            fprintf(file, "%s", isi[i][j]);
            j++;
            if (isi[i][j][0] != '\0')
                fprintf(file, ",");
        }
        fprintf(file, "\n");
        i++;
    }
    fclose(file);
}
void LoadFolder() {
    struct stat info;
    printf("Masukkan nama folder untuk dimuat : ");
    STARTLINE();
    char path[50];
    snprintf(path, sizeof(path), "%s/%s", configFolder, currentWord.tabWord);
    if (stat(path, &info) == 0 && S_ISDIR(info.st_mode)) {
        printf("Folder berhasil dimuat.\n");
        StrCpy(currentWord.tabWord, loadFolder);
    } else {
        printf("[ERROR] : Folder tidak ditemukan.\n");
        return;
    }
    // char*** res = ReadFile("comment.csv");
    // if(res == NULL) return;
    // for(int i=0;i<4;i++){
    //     PrintLStr(res[i]);
    // }
}

void LoadFileComment() {
    char*** parseResult = ReadFile("comment.csv");
    if (parseResult == NULL)
        return;
    int row = 1; // SKIP HEADER
    while (parseResult[row][0][0] != '\0') {
        Comment* cmt = malloc(sizeof(Comment));
        cmt->commentId = StrToInt(parseResult[row][0]);
        StrCpy(parseResult[row][1], cmt->postId);
        StrCpy(parseResult[row][2], cmt->authorId);
        cmt->parentCommentId = StrToInt(parseResult[row][3]);
        StrCpy(parseResult[row][4], cmt->contents);
        cmt->upVotes = StrToInt(parseResult[row][5]);
        cmt->downVotes = StrToInt(parseResult[row][6]);

        AddCommentFile(cmt);
        row++;
    }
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

void LoadVote() {
    // TO-DO: Confirm whether to use the up/downvotes of post/comment or follow the voting.csv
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
