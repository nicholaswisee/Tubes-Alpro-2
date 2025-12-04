#include "../adt/main.h"

char abusiveList[MAX_ABUSIVE][50];

void LoadAbusive() {
    char path[1100];
    snprintf(path, sizeof(path), "%s/%s", configFolder, "abusive.csv");
    FILE* file = fopen(path, "r");
    if (!file) {
        printf("[ERROR] : Gagal Buka File abusive.csv\n");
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
            continue;
        }
        abusiveList[row][i++] = currentChar;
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

boolean CheckAbuse(const char str[]) {
    int i = 0;
    int idx;
    int point;
    while (abusiveList[i][0] != '\0') {
        char nWord[50];
        StrCpy(abusiveList[i], nWord);

        idx = 0;
        while (str[idx] != '\0') {
            point = 0;
            while ((ToLower(str[idx]) == ToLower(nWord[point]))) {
                idx++;
                point++;
                if (nWord[point] == '\0') {
                    printf("[ERROR] : Konten mengandung kata abusive \"%s\".\n", nWord);
                    printf("Silahkan input ulang.\n");
                    return true;
                }
            }
            idx++;
        }
        i++;
    }
    return false;
}
