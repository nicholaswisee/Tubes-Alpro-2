#include "../adt/main.h"

char abusiveList[MAX_ABUSIVE][50];

void LoadAbusive() {
    char path[1100];
    snprintf(path, sizeof(path), "%s/%s", configFolder, "abusive.csv");
    FILE* file = fopen(path, "r");
    if (!file) {
        PrintError("[ERROR] : Gagal Buka File abusive.csv\n");
        return;
    }
    int row = 0;
    int i = 0;
    while (ADVFile(file) != -1) {
        if (currentChar == '\r')
            continue;
        if (currentChar == '\n') {
            abusiveList[row][i] = '\0';
            i = 0;
            row++;
            if (row >= MAX_ABUSIVE)
                break;
            continue;
        }
        if (i < 49) {
            abusiveList[row][i++] = currentChar;
        }
    }
    fclose(file);
}

void PrintAbusive() {
    int row = 0;
    while (row < MAX_ABUSIVE && abusiveList[row][0] != '\0') {
        printf("%s\n", abusiveList[row]);
        row++;
    }
}

boolean IsAbusive(const char word[]) {
    int i = 0;
    while (abusiveList[i][0] != '\0' && i < MAX_ABUSIVE) {
        if (StrCaseCmp(word, abusiveList[i])) {
            return true;
        }
        i++;
    }
    return false;
}

boolean CheckAbuse(const char str[]) {
    int i = 0;
    int idx = 0;
    char currWord[50];

    while (str[i] != '\0') {
        if (str[i] == BLANK || str[i] == '\n' || str[i] == '\t') {
            if (idx > 0) {
                currWord[idx] = '\0';
                if (IsAbusive(currWord)) {
                    PrintError("[ERROR] : Konten mengandung kata abusive \"%s\".\n", currWord);
                    printf("Silahkan input ulang.\n");
                    return true;
                }
                idx = 0;
            }
        } else {
            if (idx < 49) {
                currWord[idx++] = str[i];
            }
        }
        i++;
    }

    // last word
    if (idx > 0) {
        currWord[idx] = '\0';
        if (IsAbusive(currWord)) {
            PrintError("[ERROR] : Konten mengandung kata abusive \"%s\".\n", currWord);
            printf("Silahkan input ulang.\n");
            return true;
        }
    }

    return false;
}
