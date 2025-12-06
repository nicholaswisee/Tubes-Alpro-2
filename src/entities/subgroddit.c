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
    if (newId == NULL)
        return NULL;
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
    if (name[0] != 'r' || name[1] != '/') {
        PrintError("[ERROR]: Nama subgroddit harus dimulai dengan 'r/'\n");
        return NULL;
    }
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
    // Validate name length (max 53 chars including null terminator)
    if (StrLen(name) >= 53) {
        PrintError("[ERROR]: Nama subgroddit terlalu panjang! Maksimal 52 karakter.\n");
        return;
    }

    // Validate name starts with "r/"
    if (name[0] != 'r' || name[1] != '/') {
        PrintError("[ERROR]: Nama subgroddit harus dimulai dengan 'r/'\n");
        return;
    }
    // Chech if name was a null
    if (name[3] == '\0') {
        PrintError("[ERROR] : Nama subgroddit tidak boleh kosong\n");
        return;
    }
    // Check if subgroddit already exists
    if (SubgrodditExists(name)) {
        PrintError("[ERROR]: Subgroddit %s sudah ada!\n", name);
        return;
    }
    // check if the name was not abusive name
    if (CheckAbuse(name))
        return;
    // Generate new ID
    char* newId = GenerateSubgrodditId();

    // Create and insert new subgroddit
    Subgroddit* newSubgroddit = CreateSubgroddit(newId, name);
    if (newSubgroddit == NULL) {
        PrintError("[ERROR]: Gagal membuat subgroddit\n");
        free(newId);
        return;
    }

    InsertSubgroddit(newSubgroddit);
    PrintSuccess("Subgroddit %s berhasil dibuat dengan ID: %s!\n", name, newId);
    free(newId);
}

void ViewSubgroddit(const char* name, const char* mode, const char* order) {
    Subgroddit* subgroddit = FindSubgroddit(name);
    if (subgroddit == NULL) {
        PrintError("[ERROR]: Subgroddit %s tidak ditemukan!\n", name);
        return;
    }

    if (!StrCmp(mode, "HOT") && !StrCmp(mode, "NEW")) {
        PrintError("[ERROR]: Mode %s tidak valid! Silakan pilih HOT atau NEW.\n", mode);
        return;
    }

    if (!StrCmp(order, "INCR") && !StrCmp(order, "DECR")) {
        PrintError("[ERROR]: Order %s tidak valid! Silakan pilih INCR atau DECR.\n", order);
        return;
    }

    // Count posts in this subgroddit
    int postCount = 0;
    Address current = subgroddit->posts.head;
    while (current != NULL) {
        postCount++;
        current = current->next;
    }

    if (postCount == 0) {
        printf("═════════════════════════════════════════\n");
        if (StrCmp(mode, "HOT")) {
            printf("🔥  Subgroddit: %s (sorted by HOT %s)\n", name, StrCmp(order, "INCR") ? "↑" : "↓");
        } else {
            printf("🕓  Subgroddit: %s (sorted by NEW %s)\n", name, StrCmp(order, "INCR") ? "↑" : "↓");
        }
        printf("═════════════════════════════════════════\n");
        printf("Belum ada postingan di subgroddit ini.\n");
        printf("═════════════════════════════════════════\n");
        return;
    }

    // array to store posts for sorting
    Post** postArray = (Post**)malloc(postCount * sizeof(Post*));
    current = subgroddit->posts.head;
    int idx = 0;
    while (current != NULL) {
        postArray[idx] = (Post*)current->info;
        idx++;
        current = current->next;
    }

    // Sort posts based on mode
    for (int i = 0; i < postCount - 1; i++) {
        for (int j = i + 1; j < postCount; j++) {
            boolean shouldSwap = false;

            if (StrCmp(mode, "HOT")) {
                int netVotesI = postArray[i]->upVotes - postArray[i]->downVotes;
                int netVotesJ = postArray[j]->upVotes - postArray[j]->downVotes;

                if (StrCmp(order, "INCR")) {
                    shouldSwap = netVotesI > netVotesJ;
                } else {
                    shouldSwap = netVotesI < netVotesJ;
                }
            } else { // NEW
                int cmp = DateCmp(postArray[i]->createdAt, postArray[j]->createdAt);

                if (StrCmp(order, "INCR")) {
                    shouldSwap = cmp > 0;
                } else {
                    shouldSwap = cmp < 0;
                }
            }

            if (shouldSwap) {
                Post* temp = postArray[i];
                postArray[i] = postArray[j];
                postArray[j] = temp;
            }
        }
    }

    printf("═════════════════════════════════════════\n");
    if (StrCmp(mode, "HOT")) {
        printf("🔥  Subgroddit: %s (sorted by HOT %s)\n", name, StrCmp(order, "INCR") ? "↑" : "↓");
    } else {
        printf("🕓  Subgroddit: %s (sorted by NEW %s)\n", name, StrCmp(order, "INCR") ? "↑" : "↓");
    }
    printf("═════════════════════════════════════════\n");

    for (int i = 0; i < postCount; i++) {
        Post* p = postArray[i];
        char* authorUsername = FindUsernameById(p->authorId);
        if (authorUsername == NULL) {
            authorUsername = "unknown";
        }
        printf("%d. [%s] %s (%s) - oleh %s\n", i + 1, p->postId, p->title, p->createdAt, authorUsername);
    }

    printf("═════════════════════════════════════════\n");
    printf("\nGunakan VIEW_POST <ID> untuk melihat detail postingan.\n");

    free(postArray); // Free array after use
}

char* FindSubgrodditNameById(char id[]) {
    Address addr = subgroddits.head;
    while (addr != NULL) {
        Subgroddit* s = (Subgroddit*)addr->info;
        if (StrCmp(s->subgrodditId, id))
            return s->name;
        addr = addr->next;
    }
    return NULL;
}
