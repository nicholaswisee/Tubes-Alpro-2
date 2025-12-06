#include "../adt/main.h"

int timecmp(const char s1[], const char s2[]) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] < s2[i])
            return -1;
        if (s1[i] > s2[i])
            return 1;
        i++;
    }
    if (s1[i] == '\0' && s2[i] == '\0') {
        return 0;
    }
    if (s1[i] == '\0') {
        return -1;
    }
    return 1;
}

static int countComment(TreeAddress node, const char userId[]) {
    if (node == NULL)
        return 0;

    int count = 0;
    Comment* cmt = (Comment*)node->info;
    if (cmt != NULL && cmt->commentId != 0) {
        if (StrCmp(cmt->authorId, userId)) {
            count++;
        }
    }

    TreeAddress child = node->first;
    while (child != NULL) {
        count += countComment(child, userId);
        child = child->next;
    }

    return count;
}

static void InsertLatestPost(ProfileInfo* info, Post* p) {
    int n = info->latestPostCount;
    if (n < MAX_LATEST_POST) {
        info->latestPosts[n] = *p;
        info->latestPostCount++;
        int j = info->latestPostCount - 1;
        while (j > 0) {
            Post curr = info->latestPosts[j];
            Post prev = info->latestPosts[j - 1];
            if (timecmp(curr.createdAt, prev.createdAt) > 0) {
                Post temp = info->latestPosts[j];
                info->latestPosts[j] = info->latestPosts[j - 1];
                info->latestPosts[j - 1] = temp;
                j--;
            } else {
                break;
            }
        }
    } else {
        Post last = info->latestPosts[MAX_LATEST_POST - 1];
        if (timecmp(p->createdAt, last.createdAt) <= 0) {
            return;
        }

        info->latestPosts[MAX_LATEST_POST - 1] = *p;

        int j = MAX_LATEST_POST - 1;
        while (j > 0) {
            Post curr = info->latestPosts[j];
            Post prev = info->latestPosts[j - 1];
            if (timecmp(curr.createdAt, prev.createdAt) > 0) {
                Post tmp = info->latestPosts[j];
                info->latestPosts[j] = info->latestPosts[j - 1];
                info->latestPosts[j - 1] = tmp;
                j--;
            } else {
                break;
            }
        }
    }
}

boolean CreateProfileInfo(ProfileInfo* info, const char username[]) {
    if (info == NULL) {
        return false;
    }

    if (!loginStatus) {
        PrintError("[ERROR]: Anda belum melakukan login!\n");
        return false;
    }

    UserAddress node = userList.head;
    User* targetUser = NULL;

    while (node != NULL) {
        if (StrCmp(node->value.username, username)) {
            targetUser = &node->value;
            break;
        }
        node = node->next;
    }

    if (targetUser == NULL) {
        PrintError("[ERROR]: Pengguna dengan username %s tidak ditemukan.\n", username);
        return false;
    }

    info->user = targetUser;
    if (StrCmp(targetUser->user_id, currentUser.user_id)) {
        info->isCurrentUser = true;
    } else {
        info->isCurrentUser = false;
    }
    info->postCount = 0;
    info->commentCount = 0;
    info->followerCount = CountFollowers(info->user->user_id);
    info->followingCount = CountFollowing(info->user->user_id);
    info->latestPostCount = 0;

    Address postNode = posts.head;
    while (postNode != NULL) {
        Post* p = (Post*)postNode->info;
        if (p != NULL && (StrCmp(p->authorId, targetUser->user_id))) {
            info->postCount++;
            InsertLatestPost(info, p);
        }
        postNode = postNode->next;
    }

    int totalComments = 0;
    Address commentNode = comments.head;
    while (commentNode != NULL) {
        Tree* tr = (Tree*)commentNode->info;
        if (tr != NULL && tr->root != NULL) {
            totalComments += countComment(tr->root, targetUser->user_id);
        }
        commentNode = commentNode->next;
    }
    info->commentCount = totalComments;

    return true;
}

void PrintProfile(const ProfileInfo* info) {
    if (info == NULL || info->user == NULL) {
        PrintError("[ERROR]: Data profil tidak valid.\n");
        return;
    }

    const User* u = info->user;

    printf("========== PROFIL PENGGUNA ==========\n");
    printf("ID Pengguna      : %s\n", u->user_id);
    printf("Username         : %s\n", u->username);
    printf("Tanggal Bergabung: %s\n", u->created_at);
    printf("Karma            : %d\n", u->karma);
    printf("-------------------------------------\n");
    printf("Jumlah Post      : %d\n", info->postCount);
    printf("Jumlah Komentar  : %d\n", info->commentCount);
    printf("Jumlah Followers : %d\n", info->followerCount);
    printf("Jumlah Following : %d\n", info->followingCount);

    if (info->isCurrentUser) {
        printf("Status           : Ini adalah profil Anda sendiri.\n");
    } else {
        if (IsFollowing(currentUser, *u)) {
            printf("Anda mengikuti pengguna ini.\n");
        } else {
            printf("Anda tidak mengikuti pengguna ini.\n");
        }
        printf("Status           : Ini adalah profil pengguna lain.\n");
    }

    printf("\nPost terbaru:\n");
    if (info->latestPostCount == 0) {
        printf("  Pengguna ini belum memiliki post.\n");
    } else {
        for (int i = 0; i < info->latestPostCount; i++) {
            Post p = info->latestPosts[i];
            printf("  - [%s] %s (pada %s)\n", p.postId, p.title, p.createdAt);
        }
    }
    printf("=====================================\n");
}
