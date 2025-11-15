#include "../adt/user.h"
#include <stdio.h>
#include <stdlib.h>

User_list userList = {NULL};
boolean loginStatus = false;
User currentUser;

boolean user_canCreateUser(User_list *L) {
    int Neff = listuser_countNeff(L);
    return Neff < MAXUSERS;
}

void user_createUserId(int IdValue, char result[]){
    char idUser[4];
    
    int temp = IdValue;
    int digitCount = 0;

    do{
        digitCount++;
        temp /= 10;
    } while (temp != 0);

    idUser[digitCount] = '\0';
    temp = IdValue;

    for(int i = digitCount - 1; i >= 0; i--){
        idUser[i] = (temp % 10) + '0';
        temp /= 10;
    }

    ConcatStr("USER", idUser, result);
}


boolean user_createUser(char username[], char password[], User_list *L) {
    if (!user_canCreateUser(L)){
        return false;
    }

    if (user_isUserExist(L, username)){
        return false;
    }

    User newUser;
    int idValue;
    if(L->head == NULL){
        idValue = 1;
    }else {
        User lastUser = listuser_findLastUser(L);
        char tempId[8];
        StrCpy(lastUser.user_id, tempId);
        
        idValue = user_parseIdValue(tempId) + 1;
    }
    
    char userId[8];

    user_createUserId(idValue, userId);    

    StrCpy(userId, newUser.user_id);
    StrCpy(username, newUser.username);
    StrCpy(password, newUser.password);
    newUser.karma = 0;
    user_setCreatedAt(newUser.created_at);
    
    listuser_createUser(&userList, newUser);
    
    return true;
}

void user_setCreatedAt(char result[]){
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    
    sprintf(result,"%04d-%02d-%02d %02d:%02d:%02d",
        t->tm_year + 1900,
        t->tm_mon + 1,
        t->tm_mday,
        t->tm_hour,
        t->tm_min,
        t->tm_sec                               );
}

boolean user_isUserExist(User_list *L, char username[]){
    UserAddress temp = userList.head;
    while(temp != NULL){
        if (StrCmp(temp->value.username, username)){
            return true;
        }
    }
    return false;
}

int user_parseIdValue(char user_id[]){
    int idValue = 0;
    int i = 4;
    while(user_id[i] != '\0'){
        idValue = idValue * 10 + (user_id[i] - '0');
        i++;
    }
    return idValue;
}

UserAddress listuser_newUser(User value){
    UserAddress p = (UserAddress) malloc(sizeof(UserNode));
    if(p != NULL){
        p->value = value;
        p->next = NULL;
    }
    return p;
}

void listuser_createUser(User_list *L, User value){
    UserAddress p = listuser_newUser(value);
    if(p != NULL){
        if(L->head == NULL){
            L->head = p;
        } else {
            UserAddress temp = L->head;
            while(temp->next != NULL){
                temp = temp->next;
            }
            temp->next = p;
        }
    }
}

int listuser_countNeff(User_list *L){
    int Neff = 0;
    UserAddress temp = L->head;
    while(temp != NULL){
        Neff++;
        temp = temp->next;
    }
    return Neff;
}

User listuser_findLastUser(User_list *L){
    UserAddress tempHead = L->head;
    while(tempHead->next != NULL){
        tempHead = tempHead->next;
    }
    return tempHead->value;
}