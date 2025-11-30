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
} UserList;

extern UserList userList;
extern boolean loginStatus;
extern User currentUser;

/* User */
boolean CanCreateUser();

void CreateUserId(int IdValue, char result[]);

boolean CreateUser(char username[], char password[], UserList* L);

void SetUserCreatedAt(char result[]);

boolean IsUserExist(UserList* L, char username[]);

int ParseUserIdValue(char user_id[]);

/* UserList */
UserAddress NewUser(User value);

void CreateUserToUserList(UserList* L, User value);

int CountNeff(UserList* L);

char* FindUsernameById(char userId[]);

User FindUserByUsername(char username[]);

UserAddress FindUserAddressById(char userId[]);

User FindLastUser(UserList* L);

#endif
