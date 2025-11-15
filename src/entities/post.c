#include "post.h"

#include <time.h>

#include "comments.h"
#include "subgroddit.h"

List posts;

Post* CreatePost (const char* postId, const char* subgrodditId, const char* authorId, const char* title,
                  const char* content) {
    Post* newPost = (Post*)malloc (sizeof (Post));
    if (newPost) {
        StrNCpy (postId, newPost->postId, sizeof (newPost->postId));
        StrNCpy (subgrodditId, newPost->subgrodditId, sizeof (newPost->subgrodditId));
        StrNCpy (authorId, newPost->authorId, sizeof (newPost->authorId));
        StrNCpy (title, newPost->title, sizeof (newPost->title));
        StrNCpy (content, newPost->content, sizeof (newPost->content));

        time_t now = time (NULL);
        struct tm* timeInfo = localtime (&now);
        snprintf (newPost->createdAt, sizeof (newPost->createdAt), "%04d-%02d-%02d %02d:%02d:%02d",
                  timeInfo->tm_year + 1900, timeInfo->tm_mon + 1, timeInfo->tm_mday, timeInfo->tm_hour,
                  timeInfo->tm_min, timeInfo->tm_sec);
        newPost->upVotes = 0;
        newPost->downVotes = 0;
        return newPost;
    }
    return NULL;
}

Post* GetPostById (const char* postId) {
    Address current = posts.head;
    while (current != NULL) {
        Post* p = (Post*)current->info;
        if (StrCmp (p->postId, (char*)postId)) {
            return p;
        }
        current = current->next;
    }
    return NULL;
}

Post* GetPostByTitle (const char* title) {
    Address current = posts.head;
    while (current != NULL) {
        Post* p = (Post*)current->info;
        if (StrCmp (p->title, (char*)title)) {
            return p;
        }
        current = current->next;
    }
    return NULL;
}

void InsertPost (Post* p) {
    if (p == NULL) {
        return;
    }
    InsertLast (&posts, (ElType)p);
}

void ViewPost (const char* postId) {
    Post* p = GetPostById (postId);
    Subgroddit* s = GetSubgrodditById (p->subgrodditId);
    const char* r = "r/unknown";
    if (s != NULL) {
        r = s->name;
    }

    if (p) {
        printf ("═══════════════════════════════════════\n");
        printf ("[%s] %s\n", r, p->title);
        printf ("═══════════════════════════════════════\n");
        printf ("%s\n\n", p->content);
        printf ("↑ %d   ↓ %d\n\n", p->upVotes, p->downVotes);
        printf ("Komentar:\n");
        Address comment = getPostAdd (p->postId);
        if (comment) {
            Tree* commentTree = (Tree*)comment->info;
            PrintComments (commentTree->root, 0);
        } else {
            printf ("Belum terdapat komentar.\n");
        }
    } else {
        printf ("Post dengan ID %s tidak ditemukan!\n", postId);
    }
}

boolean DeletePost (const char* postId) {
    Address current = posts.head;
    Address prev = NULL;
    while (current != NULL) {
        Post* p = (Post*)current->info;
        if (StrCmp (p->postId, (char*)postId)) {
            if (prev) {
                prev->next = current->next;
            } else {
                posts.head = current->next;
            }
            free (p);
            free (current);
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

boolean PostExists (const char* postId) { return GetPostById (postId) != NULL; }
