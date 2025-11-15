#ifndef USER_H
#define USER_H

#define MAXUSERS 1000

#include <time.h>

#include "boolean.h"
#include "string.h"

typedef struct user {
    char user_id[8];
    char username[256];
    char password[20];
    int karma;
    char created_at[20];
} User;

typedef struct UserNode* UserAddress;
typedef struct UserNode {
    User value;
    UserAddress next;
} UserNode;

typedef struct {
    UserAddress head;
} User_list;

extern User_list userList;
extern boolean loginStatus;
extern User currentUser;

/* User */
boolean CanCreateUser();

void CreateUserId(int IdValue, char result[]);

boolean CreateUser(char username[], char password[], User_list* L);

void SetUserCreatedAt(char result[]);

boolean IsUserExist(User_list* L, char username[]);

int ParseUserIdValue(char user_id[]);

/* User_list */
UserAddress NewUser(User value);

void CreateUserToUserList(User_list* L, User value);

int CountNeff(User_list* L);

User FindLastUser(User_list* L);

#endif
