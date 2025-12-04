#include "../adt/main.h"

boolean ContainKey(char key[], char str[]) {
    int i = 0;
    int idx;
    while (str[i] != '\0') {
        idx = 0;
        while (ToLower(key[idx]) == ToLower(str[i])) {
            idx++;
            i++;
            if (key[idx] == '\0')
                return true;
        }
        i++;
    }
    return false;
}

void SearchUser(char key[]) {
    UserAddress usrAddr = userList.head;
    int num = 1;

    while (usrAddr != NULL) {
        if (ContainKey(key, usrAddr->value.username)) {
            if (num == 1)
                printf("Menampilkan hasil pencarian user dengan prefix \"%s\".\n", key);
            printf("%d. %s\n", num, usrAddr->value.username);
            num++;
        }
        usrAddr = usrAddr->next;
    }
    if (num == 1)
        printf("Tidak terdapat user dengan prefix\"%s\".\n", key);
}

void SearchPost(char key[]) {
    Address addr = posts.head;
    int num = 1;
    while (addr != NULL) {
        Post* p = (Post*)addr->info;
        if (ContainKey(key, p->title)) {
            if (num == 1)
                printf("Menampilkan hasil pencarian Post dengan prefix \"%s\".\n", key);
            char* subgName = FindSubgrodditNameById(p->subgrodditId);
            if (subgName == NULL) {
                printf("[ERROR] : Nama Subgroddit dengan id %s tidak ditemukan.\n", p->subgrodditId);
            }
            printf("%d. [%s] ", num, subgName);
            printf("%s\n", p->title);
            num++;
        }
        addr = addr->next;
    }
    if (num == 1)
        printf("Tidak terdapat Post dengan prefix \"%s\".\n", key);
}

void SearchSubgroddit(char key[]) {
    if (key[0] != 'r' || key[1] != '/') {
        printf("[ERROR]: Nama subgroddit harus dimulai dengan 'r/'\n");
        return;
    }
    int i = 2;
    char newKey[60];
    while (key[i] != '\0') {
        newKey[i - 2] = key[i];
        i++;
    }
    newKey[i - 2] = '\0';
    Address addr = subgroddits.head;
    int num = 1;
    while (addr != NULL) {
        Subgroddit* s = (Subgroddit*)addr->info;
        if (ContainKey(newKey, s->name)) {
            if (num == 1)
                printf("Menampilkan hasil pencarian Subgroddit dengan prefix \"%s\".\n", key);
            printf("%d. %s\n", num, s->name);
            num++;
        }
        addr = addr->next;
    }
    if (num == 1)
        printf("Tidak terdapat Post dengan prefix \"%s\".\n", key);
}
