#include "../adt/main.h"

char* GetPastTime(const char duration[], const char unit[]) {
    static char result[72];
    time_t now = time(NULL);
    struct tm* t = localtime(&now);

    int dur = StrToInt(duration);

    if (StrCmp(unit, "year")) {
        t->tm_year -= dur;
    } else if (StrCmp(unit, "month")) {
        t->tm_mon -= dur;
    } else if (StrCmp(unit, "day")) {
        t->tm_mday -= dur;
    } else if (StrCmp(unit, "hour")) {
        t->tm_hour -= dur;
    } else if (StrCmp(unit, "minute")) {
        t->tm_min -= dur;
    } else if (StrCmp(unit, "second")) {
        t->tm_sec -= dur;
    }
    mktime(t);

    sprintf(result, "%04d-%02d-%02d %02d:%02d:%02d", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, t->tm_hour,
            t->tm_min, t->tm_sec);

    return result;
}
boolean IsTimeValid(const char duration[], const char unit[]) {
    int dur = StrToInt(duration);

    if (dur < 0) {
        PrintError("[ERROR]: durasi tidak boleh negatif\n");
        return false;
    }

    if (StrCmp(unit, "year")) {
        if (dur > 100) {
            PrintError("[ERROR]: year maksimal 100\n");
            return false;
        }
    } else if (StrCmp(unit, "month")) {
        if (dur > 1200) {
            PrintError("[ERROR]: month maksimal 1200\n");
            return false;
        }
    } else if (StrCmp(unit, "day")) {
        if (dur > 36500) {
            PrintError("[ERROR]: day maksimal 36500\n");
            return false;
        }
    } else if (StrCmp(unit, "hour")) {
        if (dur > 876000) {
            PrintError("[ERROR]: hour maksimal 876000\n");
            return false;
        }
    } else if (StrCmp(unit, "minute")) {
        if (dur > 52560000) {
            PrintError("[ERROR]: minute maksimal 52560000\n");
            return false;
        }
    } else if (StrCmp(unit, "second")) {
        if (dur > 2147483647) {
            PrintError("[ERROR]: second maksimal 2147483647\n");
            return false;
        }
    } else {
        PrintError("[ERROR]: unit tidak dikenal (gunakan year/month/day/hour/minute/second)\n");
        return false;
    }

    return true;
}
void AddToList(char wordList[][50], int freq[], char word[]) {
    int i = 0;
    while (wordList[i][0] != '\0') {
        if (StrCmp(wordList[i], word)) {
            freq[i]++;
            return;
        }
        i++;
    }
    StrCpy(word, wordList[i]);
    freq[i] = 1;
}
void FreqAnalyzer(char sentence[], char wordList[][50], int freq[]) {
    int i = 0;
    int idx = 0;
    char currWord[50];
    while (sentence[i] != '\0') {
        if (sentence[i] == BLANK) {
            if (idx > 0) {
                currWord[idx] = '\0';
                AddToList(wordList, freq, currWord);
                idx = 0;
            }
        } else {
            currWord[idx++] = sentence[i];
        }
        i++;
    }
    // last word
    if (idx > 0) {
        currWord[idx] = '\0';
        AddToList(wordList, freq, currWord);
    }
}
void SortFrequency(char wordList[][50], int freq[]) {
    int count = 0;
    while (wordList[count][0] != '\0') {
        count++;
    }
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (freq[j] > freq[i]) {
                int tempFreq = freq[i];
                freq[i] = freq[j];
                freq[j] = tempFreq;

                char tempWord[50];
                StrCpy(wordList[i], tempWord);
                StrCpy(wordList[j], wordList[i]);
                StrCpy(tempWord, wordList[j]);
            }
        }
    }
}
void CommentFreqAnalyzer(TreeAddress node, char wordList[][50], int freq[]) {
    if (node == NULL)
        return;

    Comment* comment = (Comment*)node->info;
    // Check if comment is within time limit
    FreqAnalyzer(comment->contents, wordList, freq);
    // Traverse all children (replies)
    TreeAddress child = node->first;
    while (child != NULL) {
        CommentFreqAnalyzer(child, wordList, freq);
        child = child->next;
    }
}
void ShowTrending(const char subgName[], const char duration[], const char unit[]) {
    // VALIDATE FORMAT
    if (subgName[0] != 'r' || subgName[1] != '/') {
        PrintError("[ERROR]: Nama subgroddit harus dimulai dengan 'r/'\n");
        return;
    }
    if (subgName[2] == '\0') {
        PrintError("[ERROR]: Nama subgroddit tidak boleh kosong\n");
        return;
    }
    if (!SubgrodditExists(subgName)) {
        PrintError("[ERROR]: Subgroddit %s tidak ditemukan.\n", subgName);
        printf("Gunakan perintah CREATE_SUBGRODDIT untuk membuatnya terlebih dahulu.\n");
        return;
    }
    if (!IsTimeValid(duration, unit)) {
        return;
    }

    char* timeLimit = GetPastTime(duration, unit);
    Subgroddit* currSubGroddit = FindSubgroddit(subgName);

    char keyWord[1000][50] = {0};
    int freq[1000] = {0};

    Address currPostAddr = (Address)currSubGroddit->posts.head;
    while (currPostAddr != NULL) {
        Post* currPost = (Post*)currPostAddr->info;
        if (DateCmp(currPost->createdAt, timeLimit) >= 0) {
            FreqAnalyzer(currPost->title, keyWord, freq);
            FreqAnalyzer(currPost->content, keyWord, freq);

            Address currPostComAddr = getPostAdd(currPost->postId);
            if (currPostComAddr != NULL) {
                Tree* currTreeCom = (Tree*)currPostComAddr->info;
                if (currTreeCom->root != NULL && currTreeCom->root->first != NULL) {
                    TreeAddress currTreeComAddr = currTreeCom->root->first;
                    CommentFreqAnalyzer(currTreeComAddr, keyWord, freq);
                }
            }
        }
        currPostAddr = currPostAddr->next;
    }

    SortFrequency(keyWord, freq);

    int i = 0;
    if (keyWord[0][0] != '\0') {
        printf("╔═══════════════════════════════════════════════════════════╗\n");
        printf("║      TRENDING IN %s (Last %s %s)\n", subgName, duration, unit);
        printf("╚═══════════════════════════════════════════════════════════╝\n");
    }
    while (keyWord[i][0] != '\0') {
        printf("%-2d. \"%-15s\" - %-4d mentions\n", i + 1, keyWord[i], freq[i]);
        i++;
        if (i >= 10)
            break;
    }
    if (i != 0)
        printf("Hottest topic: \"%s\" in \"%s\"\n", keyWord[0], subgName);
    else
        printf("No HOT topic in last %s %s\n", duration, unit);
}
