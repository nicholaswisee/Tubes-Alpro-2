#include "../adt/main.h"

List posts;

Post* CreatePost(const char* postId, const char* subgrodditId, const char* authorId, const char* title,
                 const char* content) {
    Post* newPost = (Post*)malloc(sizeof(Post));
    if (newPost) {
        StrNCpy(postId, newPost->postId, sizeof(newPost->postId));
        StrNCpy(subgrodditId, newPost->subgrodditId, sizeof(newPost->subgrodditId));
        StrNCpy(authorId, newPost->authorId, sizeof(newPost->authorId));
        StrNCpy(title, newPost->title, sizeof(newPost->title));
        StrNCpy(content, newPost->content, sizeof(newPost->content));

        time_t now = time(NULL);
        struct tm* timeInfo = localtime(&now);
        strftime(newPost->createdAt, sizeof(newPost->createdAt), "%Y-%m-%d %H:%M:%S", timeInfo);
        newPost->upVotes = 0;
        newPost->downVotes = 0;
        return newPost;
    }
    return NULL;
}

Post* GetPostById(const char* postId) {
    Address current = posts.head;
    while (current != NULL) {
        Post* p = (Post*)current->info;
        if (StrCmp(p->postId, (char*)postId)) {
            return p;
        }
        current = current->next;
    }
    return NULL;
}

Post* GetPostByTitle(const char* title) {
    Address current = posts.head;
    while (current != NULL) {
        Post* p = (Post*)current->info;
        if (StrCmp(p->title, (char*)title)) {
            return p;
        }
        current = current->next;
    }
    return NULL;
}

void InputPost() {
    char sName[53];
    char title[256];
    char content[1024];
    int maxId = 0;

    printf("Masukkan nama Subgroddit:\n");
    STARTLINE();
    if (currentWord.length == 2) {
        PrintError("Nama Subgroddit tidak boleh kosong.\n");
        return;
    }
    StrNCpy(currentWord.tabWord, sName, sizeof(sName));
    Subgroddit* s = FindSubgroddit(sName);
    if (s == NULL) {
        PrintError(
            "Subgroddit %s belum ditemukan!\nGunakan perintah CREATE_SUBGRODDIT terlebih dahulu untuk membuatnya.\n",
            sName);
        return;
    }

    printf("Masukkan judul post:\n");
    STARTLINE();
    if (StrLen(currentWord.tabWord) >= 256) {
        PrintError("[ERROR]: Judul post terlalu panjang! Maksimal 255 karakter.\n");
        return;
    }
    if (currentWord.length == 0) {
        PrintError("Nama post tidak boleh kosong.\n");
        return;
    }
    StrNCpy(currentWord.tabWord, title, sizeof(title));

    printf("Masukkan konten post:\n");
    STARTLINE();
    if (StrLen(currentWord.tabWord) >= 1024) {
        PrintError("[ERROR]: Konten post terlalu panjang! Maksimal 1023 karakter.\n");
        return;
    }
    if (currentWord.length == 0) {
        PrintError("Nama konten post tidak boleh kosong.\n");
        return;
    }
    StrNCpy(currentWord.tabWord, content, sizeof(content));

    Address node = posts.head;
    while (node != NULL) {
        Post* current = (Post*)node->info;
        if (current != NULL) {
            int idVal = (int)strtol(current->postId + 1, NULL, 10);
            if (idVal > maxId) {
                maxId = idVal;
            }
        }
        node = node->next;
    }

    char postId[16];
    snprintf(postId, sizeof(postId), "P%03d", maxId + 1);

    Post* p = CreatePost(postId, s->subgrodditId, currentUser.user_id, title, content);
    InsertPost(p);
    PrintSuccess("Post berhasil dibuat dengan ID: %s di Subgroddit %s!\n", postId, s->name);
}

void InsertPost(Post* p) {
    if (p == NULL) {
        return;
    }
    Subgroddit* s = GetSubgrodditById(p->subgrodditId);
    if (s != NULL) {
        InsertLast(&s->posts, (ElType)p);
    }
    InsertLast(&posts, (ElType)p);
}

void ViewPost(const char* postId) {
    Post* p = GetPostById(postId);

    if (p != NULL) {
        Subgroddit* s = GetSubgrodditById(p->subgrodditId);
        const char* r = "r/unknown";
        if (s != NULL) {
            r = s->name;
        }
        printf("═══════════════════════════════════════\n");
        printf("[%s] %s\n", r, p->title);
        printf("═══════════════════════════════════════\n");
        printf("%s\n\n", p->content);
        printf("↑ %d   ↓ %d\n\n", p->upVotes, p->downVotes);
        printf("Komentar:\n");
        Address comment = getPostAdd(p->postId);
        if (comment) {
            Tree* commentTree = (Tree*)comment->info;
            int num = 1;
            PrintComments(commentTree->root, 0, &num);
        } else {
            printf("Belum terdapat komentar.\n");
        }
    } else {
        printf("Post dengan ID %s tidak ditemukan!\n", postId);
    }
}

boolean DeletePost(const char* postId) {
    Address current = posts.head;
    Address prev = NULL;
    while (current != NULL) {
        Post* p = (Post*)current->info;
        if (StrCmp(p->postId, (char*)postId)) {
            // // Only author can delete
            // if (!StrCmp(p->authorId, (char*)currentUser.user_id)) {
            //     PrintError("[ERROR] : Anda bukan author post ini.\n");
            //     return false; // Bukan author
            // }

            // Hapus semua komentar yang terkait dengan post ini (pakai DeleteComment agar ID ter-reduce)
            Address postCommAddr = getPostAdd(p->postId);
            if (postCommAddr != NULL) {
                Tree* tr = (Tree*)postCommAddr->info;
                while (tr != NULL && tr->root != NULL && tr->root->first != NULL) {
                    Comment* cmt = (Comment*)tr->root->first->info;
                    char cid[16];
                    sprintf(cid, "%d", cmt->commentId);
                    RemoveVotesByTarget("COMMENT", cid);
                    DeleteComment(p->postId, cid);
                }

                // Setelah kosong, hapus dummy + node list komentar
                if (tr != NULL && tr->root != NULL) {
                    DeleteSubtree(tr->root); // dummy root saja (kosong)
                }

                Address prevComm = NULL;
                Address currComm = comments.head;
                while (currComm != NULL && currComm != postCommAddr) {
                    prevComm = currComm;
                    currComm = currComm->next;
                }
                if (currComm != NULL) {
                    if (prevComm == NULL)
                        comments.head = currComm->next;
                    else
                        prevComm->next = currComm->next;
                    free(tr);
                    free(currComm);
                }
            }

            // Hapus vote untuk post ini
            RemoveVotesByTarget("POST", p->postId);

            // Lepas post ini dari list subgroddit terkait
            Subgroddit* s = GetSubgrodditById(p->subgrodditId);
            if (s != NULL) {
                Address prevSub = NULL;
                Address currSub = s->posts.head;
                while (currSub != NULL) {
                    if (currSub->info == p) {
                        if (prevSub == NULL)
                            s->posts.head = currSub->next;
                        else
                            prevSub->next = currSub->next;
                        free(currSub);
                        break;
                    }
                    prevSub = currSub;
                    currSub = currSub->next;
                }
            }

            if (prev) {
                prev->next = current->next;
            } else {
                posts.head = current->next;
            }
            free(p);
            free(current);
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

boolean PostExists(const char* postId) { return GetPostById(postId) != NULL; }
