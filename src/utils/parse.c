#include "../adt/main.h"

char loadFolder[30];
//Return Char[][][]
char*** ReadFile(char fileName[]){
    char path[100];
    snprintf(path, sizeof(path), "%s/%s/%s", configFolder, loadFolder, fileName);
    FILE *file = fopen(path,"r");
    if(!file){
        printf("[ERROR] : Gagal Buka File %s\n",fileName);
        return NULL;
    }
    //return dalam array 2D dengan tiap elemennya berupa String.
    return STARTFile(file);
}

void LoadFolder(){
    struct stat info;
    printf("Masukkan nama folder untuk dimuat : ");
    STARTLINE();
    char path[50];
    snprintf(path, sizeof(path), "%s/%s", configFolder, currentWord.tabWord);
    if (stat(path, &info) == 0 && S_ISDIR(info.st_mode)) {
        printf("Folder berhasil dimuat.\n");
        StrCpy(currentWord.tabWord,loadFolder);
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

// void LoadFileComment(){
//     char*** parseResult = ReadFile("comment.csv");
//     if(parseResult==NULL) return;

//     Tree* tr = (Tree*) comments.head->info;
//     TreeAddress trAddr = (TreeAddress) tr->root;
//     Comment* cmt = (Comment*) trAddr->info;
//     ...

// }