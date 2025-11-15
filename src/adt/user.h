#ifndef USER_H
#define USER_H

#define MAXUSERS 1000

#include <time.h>
#include "boolean.h"
#include "string.h"
#include "listuser.h"

typedef struct user {
    char user_id[7];
    char username[255];
    char password[20];
    int karma;
    char created_at[20];
} User;

extern User_list userList;

boolean user_canCreateUser();

void user_createUserId(int IdValue, char result[]);

boolean user_createUser(char username[], char password[], User_list *L);

void user_setCreatedAt(char result[]);

boolean user_isUserExist(char username[]);
#endif