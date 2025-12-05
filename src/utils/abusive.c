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

boolean CheckAbuse(const char str[]) {
    int i = 0;
    while (abusiveList[i][0] != '\0' && i < MAX_ABUSIVE) {
        char* nWord = abusiveList[i];
        int idx = 0;
        while (str[idx] != '\0') {
            int point = 0;
            int startIdx = idx;
            while (str[startIdx] != '\0' && ToLower(str[startIdx]) == ToLower(nWord[point])) {
                startIdx++;
                point++;
                if (nWord[point] == '\0') {
                    PrintError("[ERROR] : Konten mengandung kata abusive \"%s\".\n", nWord);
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
