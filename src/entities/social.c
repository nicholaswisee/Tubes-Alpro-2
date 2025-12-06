#include "../adt/main.h"

#define MAX_SOCIAL_RECOMMENDATIONS 10

Graph socList;
void CreateGraph() { // digunakan saat load
    int i = 0;
    UserAddress currUserList = userList.head;
    while (currUserList != NULL) {
        StrCpy(currUserList->value.user_id, socList.userId[i]);
        CreateList(&socList.follow[i]);
        // printf("[DEBUG] : %s\n",currUserList->value.username );
        i++;
        currUserList = currUserList->next;
    }
    socList.userCount = i;
}
void CreateSocialDummy(char userId[]) {
    StrCpy(userId, socList.userId[socList.userCount]);
    CreateList(&socList.follow[socList.userCount]);
    socList.userCount++;
}
int findSocialUserIndex(char userId[]) {
    for (int i = 0; i < socList.userCount; i++) {
        if (StrCmp(userId, socList.userId[i])) {
            return i;
        }
    }
    return -1;
}

void FollowUser(User usr1, char us2[], boolean silent) {
    User usr2 = FindUserByUsername(us2);
    if (usr2.user_id[0] == '\0') { // check apakah user kosong
        PrintError("[ERROR] : User dengan username %s tidak ditemukan.\n", us2);
        return;
    }
    if (IsFollowing(usr1, usr2)) {
        PrintError("[ERROR] : Anda sudah memfollow user %s.\n", usr2.username);
        return;
    }
    int idx = findSocialUserIndex(usr1.user_id); // cari user idx user Sekarang
    if (idx == -1) {
        PrintError("[ERROR1] : User dengan username %s tidak ditemukan.\n", usr1.username); // impossible to happen
        return;
    }
    UserAddress usrAddr = FindUserAddressById(usr2.user_id);
    if (usrAddr == NULL) {
        PrintError("[ERROR2] : User dengan username %s tidak ditemukan.\n", us2);
        return;
    }
    InsertLast(&socList.follow[idx], (ElType)usrAddr);
    if (!silent)
        PrintSuccess("Anda berhasil mengikuti %s.\n", usr2.username);
}

void UnFollowUser(char username[]) {
    User usr = FindUserByUsername(username);
    if (usr.user_id[0] == '\0') {
        PrintError("[ERROR] : User dengan username %s tidak ditemukan.\n", username);
        return;
    }
    if (!IsFollowing(currentUser, usr)) {
        PrintError("[ERROR] : Anda tidak sedang memfollow user %s.\n", usr.username);
        return;
    }
    int idx = findSocialUserIndex(currentUser.user_id); // cari user idx user Sekarang
    if (idx == -1) {
        PrintError("[ERROR] : User dengan username %s tidak ditemukan.\n",
                   currentUser.username); // impossible to happen
        return;
    }
    UserAddress usrAddr = FindUserAddressById(usr.user_id);
    if (usrAddr == NULL) {
        PrintError("[ERROR] : User dengan username %s tidak ditemukan.\n", usr.username);
        return;
    }
    List* L = &socList.follow[idx];
    Address curr = L->head;
    Address prev = NULL;

    while (curr != NULL) {
        if ((UserAddress)curr->info == usrAddr) {
            if (prev == NULL) {
                // node di awal
                L->head = L->head->next;
                free(curr);
            } else {
                // node di tengah / akhir
                prev->next = curr->next;
                free(curr);
            }
            PrintSuccess("Anda berhasil berhenti mengikuti %s.\n", usr.username);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    PrintError("[ERROR] : Anda tidak memfollow user %s.\n", usr.username);
}

void PrintFollowers(char username[]) {
    User usr = FindUserByUsername(username);
    if (usr.user_id[0] == '\0') {
        PrintError("[ERROR] : User dengan username %s tidak ditemukan.\n", username);
        return;
    }
    int count = 0;
    for (int idx = 0; idx < socList.userCount; idx++) {
        Address curr = socList.follow[idx].head;
        while (curr != NULL) {
            UserAddress usrAddr = (UserAddress)curr->info;
            if (StrCmp(usrAddr->value.username, usr.username)) { // klo di daftar mengikuti (userId[idx]) terdapat usr,
                                                                 // berarti usrId[idx] adalah follower usr.
                count++;
                if (count == 1)
                    printf("Pengikut %s : \n", usr.username);
                char* followerName = FindUsernameById(socList.userId[idx]);
                if (followerName != NULL)
                    printf("%d. %s.\n", count, followerName);
                else
                    printf("%d. (unknown).\n", count);
            }
            curr = curr->next;
        }
    }
    if (count == 0)
        printf("User %s tidak memiliki pengikut.\n", usr.username);
}

void PrintFollowing(char username[]) {
    User usr = FindUserByUsername(username);
    if (usr.user_id[0] == '\0') {
        PrintError("[ERROR] : User dengan username %s tidak ditemukan.\n", username);
        return;
    }
    int idx = findSocialUserIndex(usr.user_id);
    if (idx == -1) {
        PrintError("[ERROR] : User dengan username %s tidak ditemukan.\n", username);
        return;
    }
    Address curr = socList.follow[idx].head;
    int num = 1;
    if (curr != NULL)
        printf("%s mengikuti : \n", usr.username);
    else
        printf("User %s tidak mengikuti siapapun.\n", usr.username);
    while (curr != NULL) {
        UserAddress usrAddr = (UserAddress)curr->info;
        printf("%d. %s.\n", num, usrAddr->value.username);
        num++;
        curr = curr->next;
    }
}

boolean IsFollowing(User usr1, User usr2) {
    int usr1Idx = findSocialUserIndex(usr1.user_id);
    if (usr1Idx == -1)
        return false;

    Address currAddr = socList.follow[usr1Idx].head;
    while (currAddr != NULL) {
        UserAddress currUserAddr = (UserAddress)currAddr->info;
        if (StrCmp(currUserAddr->value.user_id, usr2.user_id)) {
            return true;
        }
        currAddr = currAddr->next;
    }
    return false;
}
int CountMutual(User usr) {
    int currUsrIdx = findSocialUserIndex(currentUser.user_id);
    if (currUsrIdx == -1)
        return 0;

    char counted[100][8];
    int countedSize = 0;
    int mutual = 0;

    Address firstLayerAddr = socList.follow[currUsrIdx].head;
    while (firstLayerAddr != NULL) {                                    // looping semua first layer following
        UserAddress firstLayerUser = (UserAddress)firstLayerAddr->info; // first layer user yg difollow

        // Check first layer follow usr
        if (IsFollowing(firstLayerUser->value, usr)) {
            boolean alreadyCounted = false;
            // cek apakah sudah ad nodenya?
            for (int i = 0; i < countedSize; i++) {
                if (StrCmp(counted[i], firstLayerUser->value.user_id)) {
                    alreadyCounted = true;
                    break;
                }
            }
            if (!alreadyCounted) { // jik abelum ad
                StrCpy(firstLayerUser->value.user_id, counted[countedSize++]);
                mutual++;
            }
        }

        // Check second layer
        int firstLayerIdx = findSocialUserIndex(firstLayerUser->value.user_id);
        Address secLayerAddr = socList.follow[firstLayerIdx].head;
        while (secLayerAddr != NULL) {
            UserAddress secLayerUser = (UserAddress)secLayerAddr->info;

            if (IsFollowing(secLayerUser->value, usr)) {
                boolean alreadyCounted = false;
                for (int i = 0; i < countedSize; i++) {
                    if (StrCmp(counted[i], secLayerUser->value.user_id)) {
                        alreadyCounted = true;
                        break;
                    }
                }
                if (!alreadyCounted) {
                    StrCpy(secLayerUser->value.user_id, counted[countedSize++]);
                    mutual++;
                }
            }
            secLayerAddr = secLayerAddr->next;
        }

        firstLayerAddr = firstLayerAddr->next;
    }
    return mutual;
}

void ShowFriendRecommendation() {
    int currUsrIdx = findSocialUserIndex(currentUser.user_id);
    if (currUsrIdx == -1) {
        PrintError("[ERROR] : Data pengguna saat ini tidak ditemukan dalam graph sosial.\n");
        return;
    }

    char recIds[MAX_SOCIAL_RECOMMENDATIONS][8];
    int recMutual[MAX_SOCIAL_RECOMMENDATIONS];
    int recCount = 0;

    // BFS setup - pakai 2 array paralel sebagai queue
    int queueIdx[100];   // menyimpan userIdx
    int queueDepth[100]; // menyimpan depth
    int front = 0, rear = 0;
    boolean visited[100];
    for (int i = 0; i < socList.userCount; i++) {
        visited[i] = false;
    }

    queueIdx[rear] = currUsrIdx;
    queueDepth[rear] = 0;
    rear++;
    visited[currUsrIdx] = true;

    while (front < rear) {

        int currentIdx = queueIdx[front];
        int currentDepth = queueDepth[front];
        front++;

        // Jika depth >= 2, insert candidate
        if (currentDepth >= 2) {
            UserAddress candidateAddr = FindUserAddressById(socList.userId[currentIdx]);
            if (candidateAddr != NULL) {
                // Skip jika sudah di-follow atau diri sendiri
                if (!StrCmp(candidateAddr->value.user_id, currentUser.user_id) &&
                    !IsFollowing(currentUser, candidateAddr->value)) {
                    if (findRecommendationIndex(recIds, recCount, candidateAddr->value.user_id) == -1) {
                        int mutual = CountMutual(candidateAddr->value);
                        insertRecommendation(recIds, recMutual, &recCount, candidateAddr->value.user_id, mutual);
                    }
                }
            }
            if (currentDepth == 3) {
                continue; // stop di layer 3
            }
        }

        // Explore following
        Address followAddr = socList.follow[currentIdx].head;
        while (followAddr != NULL) {
            UserAddress followUser = (UserAddress)followAddr->info;
            int followIdx = findSocialUserIndex(followUser->value.user_id);

            if (followIdx != -1 && !visited[followIdx] && rear < 100) {
                visited[followIdx] = true;
                queueIdx[rear] = followIdx;
                queueDepth[rear] = currentDepth + 1;
                rear++;
            }
            followAddr = followAddr->next;
        }
    }

    if (recCount == 0) {
        printf("Tidak ada rekomendasi teman untuk %s saat ini.\n", currentUser.username);
        return;
    }

    sortRecommendations(recIds, recMutual, recCount);
    printf("Rekomendasi teman untuk %s:\n", currentUser.username);
    for (int i = 0; i < recCount; i++) {
        char* username = FindUsernameById(recIds[i]);
        if (username == NULL)
            username = recIds[i];
        printf("%d. %s (%d mutual)\n", i + 1, username, recMutual[i]);
    }
}

int findRecommendationIndex(char recIds[][8], int recCount, const char* userId) {
    for (int i = 0; i < recCount; i++) {
        if (StrCmp(recIds[i], (char*)userId))
            return i;
    }
    return -1;
}

void insertRecommendation(char recIds[][8], int recMutual[], int* recCount, const char* userId, int mutualCount) {
    if (mutualCount <= 0)
        return;

    int idx = findRecommendationIndex(recIds, *recCount, userId);
    if (idx != -1) {
        recMutual[idx] = mutualCount;
        return;
    }

    if (*recCount < MAX_SOCIAL_RECOMMENDATIONS) { // Tambahin ke paling bawah (tempat kosong)
        StrCpy((char*)userId, recIds[*recCount]);
        recMutual[*recCount] = mutualCount;
        (*recCount)++;
    } else {
        int minIdx = 0;
        for (int i = 1; i < MAX_SOCIAL_RECOMMENDATIONS; i++) { // cari indeks paling kecil di recMutual
            if (recMutual[i] < recMutual[minIdx])
                minIdx = i;
        }
        if (mutualCount > recMutual[minIdx]) { // replace recids dan recmutual jika data yg diinsert > recmutual min
            StrCpy((char*)userId, recIds[minIdx]);
            recMutual[minIdx] = mutualCount;
        }
    }
}

void sortRecommendations(char recIds[][8], int recMutual[], int recCount) {
    for (int i = 0; i < recCount - 1; i++) { // selection sort
        for (int j = i + 1; j < recCount; j++) {
            if (recMutual[j] > recMutual[i]) {
                int tempCount = recMutual[i];
                recMutual[i] = recMutual[j];
                recMutual[j] = tempCount;

                char tempId[8];
                StrCpy(recIds[i], tempId);
                StrCpy(recIds[j], recIds[i]);
                StrCpy(tempId, recIds[j]);
            }
        }
    }
}

int CountFollowers(char userId[]) {
    int count = 0;
    for (int idx = 0; idx < socList.userCount; idx++) {
        Address curr = socList.follow[idx].head;
        while (curr != NULL) {
            UserAddress usrAddr = (UserAddress)curr->info;
            if (StrCmp(usrAddr->value.user_id, userId)) { // klo di daftar mengikuti (userId[idx]) terdapat usr, berarti
                                                          // usrId[idx] adalah follower usr.
                count++;
            }
            curr = curr->next;
        }
    }
    return count;
}

int CountFollowing(char userId[]) {
    int idx = findSocialUserIndex(userId);
    if (idx == -1) {
        PrintError("[ERROR] : User dengan id %s tidak ditemukan.\n", userId);
        return 0;
    }
    Address currAddr = socList.follow[idx].head;
    int counter = 0;
    while (currAddr != NULL) {
        counter++;
        currAddr = currAddr->next;
    }
    return counter;
}
