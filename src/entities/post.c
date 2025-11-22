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
    char* s;
    printf("Masukkan nama Subgroddit:\n>> ");
    if (FindSubgroddit(currentCmd.attribute[0]) == NULL) {
        printf("Subgroddit %s belum ditemukan!\nGunakan perintah CREATE_SUBGRODDIT terlebih dahulu untuk membuatnya.",
               s);
        return;
    }
    StrCpy(currentCmd.attribute[0], s);
    char* p;
    printf("Masukkan judul post:\n>> ");
    StrCpy(currentCmd.attribute[0], p);
    char* pContent;
    // TO-DO: semua input, crosscheck nama post sama, etc.
}

void InsertPost(Post* p) {
    if (p == NULL) {
        return;
    }
    InsertLast(&posts, (ElType)p);
}

void ViewPost(const char* postId) {
    Post* p = GetPostById(postId);
    Subgroddit* s = GetSubgrodditById(p->subgrodditId);
    const char* r = "r/unknown";
    if (s != NULL) {
        r = s->name;
    }

    if (p) {
        printf("═══════════════════════════════════════\n");
        printf("[%s] %s\n", r, p->title);
        printf("═══════════════════════════════════════\n");
        printf("%s\n\n", p->content);
        printf("↑ %d   ↓ %d\n\n", p->upVotes, p->downVotes);
        printf("Komentar:\n");
        Address comment = getPostAdd(p->postId);
        if (comment) {
            Tree* commentTree = (Tree*)comment->info;
            PrintComments(commentTree->root, 0);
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
            if (!StrCmp(p->authorId, (char*)currentUser.user_id)) {
                return false; // Bukan author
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
