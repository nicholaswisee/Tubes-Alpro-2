#include "../adt/main.h"

List votes;

Vote* CreateVote(const char* userId, const char* targetType, const char* targetId, const int voteType) {
    Vote* newVote = (Vote*)malloc(sizeof(Vote));
    if (newVote) {
        StrNCpy(userId, newVote->userId, sizeof(newVote->userId));
        StrNCpy(targetType, newVote->targetType, sizeof(newVote->targetType));
        StrNCpy(targetId, newVote->targetId, sizeof(newVote->targetId));
        newVote->voteType = voteType;
        return newVote;
    }
    return NULL;
}

Vote* GetVote(const char* userId, const char* targetType, const char* targetId) {
    Address current = votes.head;
    while (current != NULL) {
        Vote* v = (Vote*)current->info;
        if (StrCmp(v->userId, userId) && StrCmp(v->targetType, targetType) && StrCmp(v->targetId, targetId)) {
            return v;
        }
        current = current->next;
    }
    return NULL;
}

void InsertVote(Vote* v) {
    if (v == NULL) {
        return;
    }
    InsertLast(&votes, (ElType)v);
}

boolean UpVote(const char* targetType, const char* postId, const char* targetId) {
    if (!loginStatus) {
        PrintError("Anda belum melakukan autentikasi!\n");
        return false;
    }

    Post* post = NULL;
    Comment* comment = NULL;

    if (StrCmp(targetType, "POST")) {
        post = GetPostById(postId);
        if (post == NULL) {
            PrintError("Post [%s] tidak ditemukan!\n", postId);
            return false;
        }
    } else if (StrCmp(targetType, "COMMENT")) {
        Post* parent = GetPostById(postId);
        if (parent == NULL) {
            PrintError("Post [%s] tidak ditemukan!\n", postId);
            return false;
        }

        Address p = getPostAdd((char*)postId);
        if (p == NULL) {
            PrintError("Comment [%s] pada post dengan [%s] tidak ditemukan!\n", targetId, postId);
            return false;
        }

        TreeAddress c = getCommentAddr(p, StrToInt(targetId));
        if (c == NULL) {
            PrintError("Comment [%s] pada post [%s] tidak ditemukan!\n", targetId, postId);
            return false;
        }

        comment = (Comment*)c->info;
    } else {
        PrintError("Jenis target tidak valid.\n");
        return false;
    }

    if (IsSelfVote(targetType, postId, targetId)) {
        if (StrCmp(targetType, "POST")) {
            PrintError("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        } else {
            PrintError("Anda tidak dapat memberikan vote pada comment Anda sendiri!\n");
        }
        return false;
    }

    Vote* currentVote = GetVote(currentUser.user_id, targetType, targetId);
    if (currentVote == NULL) {
        Vote* newVote = (Vote*)malloc(sizeof(Vote));
        if (newVote == NULL) {
            return false;
        }

        StrNCpy(currentUser.user_id, newVote->userId, sizeof(newVote->userId));
        StrNCpy(targetType, newVote->targetType, sizeof(newVote->targetType));
        StrNCpy(targetId, newVote->targetId, sizeof(newVote->targetId));
        newVote->voteType = 1;

        InsertVote(newVote);

        if (StrCmp(targetType, "POST")) {
            post->upVotes += 1;
            PrintSuccess("Anda berhasil memberikan upvote pada post [%s].\n", postId);
        } else {
            comment->upVotes += 1;
            PrintSuccess("Anda berhasil memberikan upvote pada comment [%s] di post [%s].\n", targetId, postId);
        }

        return true;
    }

    if (currentVote->voteType == 1) {
        if (StrCmp(targetType, "POST")) {
            printf("Anda sudah memberikan upvote pada post [%s].\n", postId);
        } else {
            printf("Anda sudah memberikan upvote pada comment [%s] di post [%s].\n", targetId, postId);
        }
        return false;
    }

    if (currentVote->voteType == -1) {
        currentVote->voteType = 1;
        if (StrCmp(targetType, "POST")) {
            post->upVotes += 1;
            post->downVotes -= 1;
            PrintSuccess("Vote Anda pada post [%s] berhasil diubah menjadi upvote.\n", postId);
        } else {
            comment->upVotes += 1;
            comment->downVotes -= 1;
            PrintSuccess("Vote Anda pada comment [%s] di post [%s] berhasil diubah menjadi upvote.\n", targetId,
                         postId);
        }
        return true;
    }

    return false;
}

boolean DownVote(const char* targetType, const char* postId, const char* targetId) {
    if (!loginStatus) {
        PrintError("Anda belum melakukan autentikasi!\n");
        return false;
    }

    Post* post = NULL;
    Comment* comment = NULL;

    if (StrCmp(targetType, "POST")) {
        post = GetPostById(postId);
        if (post == NULL) {
            PrintError("Post [%s] tidak ditemukan!\n", postId);
            return false;
        }
    } else if (StrCmp(targetType, "COMMENT")) {
        Post* parent = GetPostById(postId);
        if (parent == NULL) {
            PrintError("Post [%s] tidak ditemukan!\n", postId);
            return false;
        }

        Address p = getPostAdd((char*)postId);
        if (p == NULL) {
            PrintError("Comment [%s] pada post [%s] tidak ditemukan!\n", targetId, postId);
            return false;
        }

        TreeAddress c = getCommentAddr(p, StrToInt(targetId));
        if (c == NULL) {
            PrintError("Comment [%s] pada post [%s] tidak ditemukan!\n", targetId, postId);
            return false;
        }

        comment = (Comment*)c->info;
    } else {
        PrintError("Jenis target tidak valid.\n");
        return false;
    }

    if (IsSelfVote(targetType, postId, targetId)) {
        if (StrCmp(targetType, "POST")) {
            PrintError("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        } else {
            PrintError("Anda tidak dapat memberikan vote pada comment Anda sendiri!\n");
        }
        return false;
    }

    Vote* currentVote = GetVote(currentUser.user_id, targetType, targetId);
    if (currentVote == NULL) {
        Vote* newVote = (Vote*)malloc(sizeof(Vote));
        if (newVote == NULL) {
            return false;
        }

        StrNCpy(currentUser.user_id, newVote->userId, sizeof(newVote->userId));
        StrNCpy(targetType, newVote->targetType, sizeof(newVote->targetType));
        StrNCpy(targetId, newVote->targetId, sizeof(newVote->targetId));
        newVote->voteType = -1;

        InsertVote(newVote);

        if (StrCmp(targetType, "POST")) {
            post->downVotes += 1;
            PrintSuccess("Anda berhasil memberikan downvote pada post [%s].\n", postId);
        } else {
            comment->downVotes += 1;
            PrintSuccess("Anda berhasil memberikan downvote pada comment [%s] di post [%s].\n", targetId, postId);
        }
        return true;
    }

    if (currentVote->voteType == -1) {
        if (StrCmp(targetType, "POST")) {
            printf("Anda sudah memberikan downvote pada post [%s].\n", postId);
        } else {
            printf("Anda sudah memberikan downvote pada comment [%s] di post [%s].\n", targetId, postId);
        }
        return false;
    }

    if (currentVote->voteType == 1) {
        currentVote->voteType = -1;
        if (StrCmp(targetType, "POST")) {
            post->upVotes -= 1;
            post->downVotes += 1;
            PrintSuccess("Vote Anda pada post [%s] berhasil diubah menjadi downvote.\n", postId);
        } else {
            comment->upVotes -= 1;
            comment->downVotes += 1;
            PrintSuccess("Vote Anda pada comment [%s] di post [%s] berhasil diubah menjadi downvote.\n", targetId,
                         postId);
        }
        return true;
    }

    return false;
}

boolean UndoVote(const char* targetType, const char* postId, const char* targetId) {
    if (!loginStatus) {
        PrintError("Anda belum melakukan autentikasi!\n");
        return false;
    }

    Post* post = NULL;
    Comment* comment = NULL;

    if (StrCmp(targetType, "POST")) {
        post = GetPostById(postId);
        if (post == NULL) {
            PrintError("Post [%s] tidak ditemukan!\n", postId);
            return false;
        }
    } else if (StrCmp(targetType, "COMMENT")) {
        Post* parent = GetPostById(postId);
        if (parent == NULL) {
            PrintError("Post [%s] tidak ditemukan!\n", postId);
            return false;
        }

        Address p = getPostAdd((char*)postId);
        if (p == NULL) {
            PrintError("Comment [%s] pada post [%s] tidak ditemukan!\n", targetId, postId);
            return false;
        }

        TreeAddress c = getCommentAddr(p, StrToInt(targetId));
        if (c == NULL) {
            PrintError("Comment [%s] pada post [%s] tidak ditemukan!\n", targetId, postId);
            return false;
        }

        comment = (Comment*)c->info;
    } else {
        PrintError("Jenis target tidak valid.\n");
        return false;
    }

    Vote* currentVote = GetVote(currentUser.user_id, targetType, targetId);
    if (currentVote == NULL) {
        if (StrCmp(targetType, "POST")) {
            PrintError("Anda belum memberikan vote pada post [%s].\n", postId);
        } else {
            PrintError("Anda belum memberikan vote pada comment [%s] di post [%s].\n", targetId, postId);
        }
        return false;
    }

    if (currentVote->voteType == 1) {
        if (StrCmp(targetType, "POST")) {
            post->upVotes -= 1;
        } else {
            comment->upVotes -= 1;
        }
    } else if (currentVote->voteType == -1) {
        if (StrCmp(targetType, "POST")) {
            post->downVotes -= 1;
        } else {
            comment->downVotes -= 1;
        }
    }

    RemoveVote(currentUser.user_id, targetType, targetId);
    if (StrCmp(targetType, "POST")) {
        PrintSuccess("Vote Anda pada post [%s] berhasil dibatalkan.\n", postId);
    } else {
        PrintSuccess("Vote Anda pada comment [%s] di post [%s] berhasil dibatalkan.\n", targetId, postId);
    }
    return true;
}

boolean IsSelfVote(const char* targetType, const char* postId, const char* targetId) {
    if (!loginStatus)
        return false;

    if (StrCmp(targetType, "POST")) {
        Post* p = GetPostById(postId);
        return p != NULL && StrCmp(p->authorId, currentUser.user_id);
    }

    if (StrCmp(targetType, "COMMENT")) {
        char pId[16];
        char tId[16];
        StrNCpy(postId, pId, sizeof(pId));
        StrNCpy(targetId, tId, sizeof(tId));

        Address p = getPostAdd(pId);
        if (p == NULL)
            return false;

        TreeAddress c = getCommentAddr(p, StrToInt(tId));
        if (c == NULL)
            return false;

        Comment* comment = (Comment*)c->info;
        return StrCmp(comment->authorId, currentUser.user_id);
    }

    return false;
}

boolean RemoveVote(const char* userId, const char* targetType, const char* targetId) {
    Address current = votes.head;
    Address p = NULL;
    while (current != NULL) {
        Vote* v = (Vote*)current->info;
        if (StrCmp(v->userId, userId) && StrCmp(v->targetType, targetType) && StrCmp(v->targetId, targetId)) {
            if (p == NULL) {
                votes.head = current->next;
            } else {
                p->next = current->next;
            }
            free(v);
            free(current);
            return true;
        }
        p = current;
        current = current->next;
    }
    return false;
}

void RemoveVotesByTarget(const char* targetType, const char* targetId) {
    Address current = votes.head;
    Address prev = NULL;
    while (current != NULL) {
        Vote* v = (Vote*)current->info;
        if (StrCmp(v->targetType, targetType) && StrCmp(v->targetId, targetId)) {
            Address del = current;
            current = current->next;
            if (prev == NULL)
                votes.head = current;
            else
                prev->next = current;
            free(v);
            free(del);
            continue;
        }
        prev = current;
        current = current->next;
    }
}

boolean HasVoted(const char* userId, const char* targetType, const char* targetId) {
    return GetVote(userId, targetType, targetId) != NULL;
}
