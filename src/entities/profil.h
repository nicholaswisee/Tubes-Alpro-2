#ifndef PROFILE_H
#define PROFILE_H

typedef struct user User;

#define MAX_LATEST_POST 3

typedef struct {
    User* user;
    boolean isCurrentUser;
    int postCount;
    int commentCount;
    int followerCount;
    int followingCount;
    int latestPostCount;
    Post latestPosts[MAX_LATEST_POST];
} ProfileInfo;

boolean CreateProfileInfo(ProfileInfo* info, const char username[]);

void PrintProfile(const ProfileInfo* info);

#endif
