#include "../adt/listuser.h"

Address listuser_newUser(User value){
    Address p = (Address) malloc(sizeof(Node));
    if(p != NULL){
        p->value = value;
        p->next = NULL;
    }
    return p;
}

void listuser_createUser(User_list *L, User value){
    Address p = listuser_newUser(value);
    if(p != NULL){
        if(L->head == NULL){
            L->head = p;
        } else {
            Address temp = L->head;
            while(temp->next != NULL){
                temp = temp->next;
            }
            temp->next = p;
        }
    }
}

int listuser_countNeff(User_list *L){
    int Neff = 0;
    Address temp = L->head;
    while(temp != NULL){
        Neff++;
        temp = temp->next;
    }
    return Neff;
}

User listuser_findLastUser(User_list *L){
    Address tempHead = L->head;
    while(tempHead->next != NULL){
        tempHead = tempHead->next;
    }
    return tempHead->value;
}