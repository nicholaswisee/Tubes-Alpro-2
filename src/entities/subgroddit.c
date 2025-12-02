#include "../adt/main.h"

List subgroddits;

char* GenerateSubgrodditId() {
    int maxId = 0;
    Address current = subgroddits.head;
    while (current != NULL) {
        Subgroddit* s = (Subgroddit*)current->info;
        if (s != NULL) {
            int idVal = (int)StrToInt(s->subgrodditId + 1);
            if (idVal > maxId) {
                maxId = idVal;
            }
        }
        current = current->next;
    }
    char* newId = (char*)malloc(6 * sizeof(char));
    int nextId = (maxId + 1) % 1000;
    snprintf(newId, 6, "S%03d", nextId);
    return newId;
}

Subgroddit* CreateSubgroddit(const char* id, const char* name) {
    Subgroddit* newSubgroddit = (Subgroddit*)malloc(sizeof(Subgroddit));
    if (newSubgroddit != NULL) {
        StrNCpy(id, newSubgroddit->subgrodditId, sizeof(newSubgroddit->subgrodditId));
        StrNCpy(name, newSubgroddit->name, sizeof(newSubgroddit->name));
        newSubgroddit->posts.head = NULL; // Initialize the posts list
    }
    return newSubgroddit;
}

Subgroddit* FindSubgroddit(const char* name) {
    Address current = subgroddits.head;
    while (current != NULL) {
        Subgroddit* s = (Subgroddit*)current->info;
        if (StrCmp(s->name, name) == true) {
            return s;
        }
        current = current->next;
    }
    return NULL;
}

Subgroddit* GetSubgrodditById(const char* id) {
    Address current = subgroddits.head;
    while (current != NULL) {
        Subgroddit* s = (Subgroddit*)current->info;
        if (StrCmp(s->subgrodditId, (char*)id)) {
            return s;
        }
        current = current->next;
    }
    return NULL;
}

void InsertSubgroddit(Subgroddit* s) {
    if (s == NULL) {
        return;
    }
    InsertLast(&subgroddits, (ElType)s);
}

boolean DeleteSubgroddit(const char* name) {
    Address current = subgroddits.head;
    Address prev = NULL;
    while (current != NULL) {
        Subgroddit* s = (Subgroddit*)current->info;
        if (StrCmp(s->name, name) == true) {
            // Found the subgroddit to delete
            if (prev == NULL) {
                // Deleting head
                subgroddits.head = current->next;
            } else {
                prev->next = current->next;
            }
            free(s);       // Free the subgroddit memory
            free(current); // Free the node memory
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false; // Not found
}

boolean SubgrodditExists(const char* name) { return FindSubgroddit(name) != NULL; }

void CreateSubgrodditCommand(const char* name) {
    // Validate name starts with "r/"
    if (name[0] != 'r' || name[1] != '/') {
        printf("[ERROR]: Nama subgroddit harus dimulai dengan 'r/'\n");
        return;
    }

    // Check if subgroddit already exists
    if (SubgrodditExists(name)) {
        printf("[ERROR]: Subgroddit %s sudah ada!\n", name);
        return;
    }

    // Generate new ID
    char* newId = GenerateSubgrodditId();

    // Create and insert new subgroddit
    Subgroddit* newSubgroddit = CreateSubgroddit(newId, name);
    if (newSubgroddit == NULL) {
        printf("[ERROR]: Gagal membuat subgroddit\n");
        free(newId);
        return;
    }

    InsertSubgroddit(newSubgroddit);
    printf("Subgroddit %s berhasil dibuat dengan ID: %s!\n", name, newId);
    free(newId);
}
