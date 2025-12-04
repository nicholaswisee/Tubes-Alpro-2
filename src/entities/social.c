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

void FollowUser(User usr1, User usr2) {
    if (IsFollowing(usr1, usr2)) {
        printf("[ERROR] : Anda sudah memfollow user %s.\n", usr2.username);
        return;
    }
    int idx = findSocialUserIndex(usr1.user_id); // cari user idx user Sekarang
    if (idx == -1) {
        printf("[ERROR1] : User dengan username %s tidak ditemukan.\n", usr1.username); // impossible to happen
        return;
    }
    UserAddress usrAddr = FindUserAddressById(usr2.user_id);
    if (usrAddr == NULL) {
        printf("[ERROR2] : User dengan username %s tidak ditemukan.\n", usr2.username);
        return;
    }
    InsertLast(&socList.follow[idx], (ElType)usrAddr);
}

void UnFollowUser(User usr) {
    if (!IsFollowing(currentUser, usr)) {
        printf("[ERROR] : Anda tidak sedang memfollow user %s.\n", usr.username);
        return;
    }
    int idx = findSocialUserIndex(currentUser.user_id); // cari user idx user Sekarang
    if (idx == -1) {
        printf("[ERROR] : User dengan username %s tidak ditemukan.\n", currentUser.username); // impossible to happen
        return;
    }
    UserAddress usrAddr = FindUserAddressById(usr.user_id);
    if (usrAddr == NULL) {
        printf("[ERROR] : User dengan username %s tidak ditemukan.\n", usr.username);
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
            printf("Anda berhasil berhenti mengikuti %s.\n", usr.username);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    printf("[ERROR] : Anda tidak memfollow user %s.\n", usr.username);
}

void PrintFollowers(User usr) {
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
                printf("%d. %s.\n", count, FindUsernameById(socList.userId[idx]));
            }
            curr = curr->next;
        }
    }
    if (count == 0)
        printf("User %s tidak memiliki pengikut.\n", usr.username);
}

void PrintFollowing(User usr) {
    int idx = findSocialUserIndex(usr.user_id);
    if (idx == -1) {
        printf("[ERROR] : User dengan username %s tidak ditemukan.\n", usr.username);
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

    int mutual = 0;
    Address currUserSocAddr = socList.follow[currUsrIdx].head;
    while (currUserSocAddr != NULL) {
        UserAddress currUserAddr = (UserAddress)currUserSocAddr->info;
        if (IsFollowing(currUserAddr->value, usr)) { // jika following dari curr user memfollow usr, maka mutual++
            mutual++;
        }
        currUserSocAddr = currUserSocAddr->next;
    }
    return mutual;
}

void ShowFriendRecommendation() {
    int currUsrIdx = findSocialUserIndex(currentUser.user_id);
    if (currUsrIdx == -1) {
        printf("[ERROR] : Data pengguna saat ini tidak ditemukan dalam graph sosial.\n");
        return;
    }

    char recIds[MAX_SOCIAL_RECOMMENDATIONS][8];
    int recMutual[MAX_SOCIAL_RECOMMENDATIONS];
    int recCount = 0;

    Address currUserSocAddr = socList.follow[currUsrIdx].head;
    while (currUserSocAddr != NULL) { // loop semua list dari following curruser
        UserAddress currUserAddr = (UserAddress)currUserSocAddr->info;
        int tempUsrIdx =
            findSocialUserIndex(currUserAddr->value.user_id); // ambil idxList dari following followingnya curruser
        if (tempUsrIdx != -1) {
            Address tempUserSocAddr = socList.follow[tempUsrIdx].head;
            while (tempUserSocAddr != NULL) {
                UserAddress tempUserAddr = (UserAddress)tempUserSocAddr->info;
                if (!StrCmp(tempUserAddr->value.user_id, currentUser.user_id) &&
                    !IsFollowing(
                        currentUser,
                        tempUserAddr->value)) { // Skip jika itu adalah orang yang sudah difollow atau diri sendiri
                    if (findRecommendationIndex(recIds, recCount, tempUserAddr->value.user_id) ==
                        -1) { // kalau belum ad di list, maka insert
                        int mutual = CountMutual(tempUserAddr->value);
                        insertRecommendation(recIds, recMutual, &recCount, tempUserAddr->value.user_id, mutual);
                    }
                }
                tempUserSocAddr = tempUserSocAddr->next;
            }
        }
        currUserSocAddr = currUserSocAddr->next;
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
        printf("[ERROR] : User dengan id %s tidak ditemukan.\n", userId);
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
