#ifndef VOTING_H
#define VOTING_H

typedef struct {
    char userId[8];
    char targetType[8];
    char targetId[16]; // POST: PXXX, COMMENT: X
    int voteType;      // Up: 1, Down: -1
} Vote;

extern List votes;

/* Membuat Vote baru */
Vote* CreateVote(const char* userId, const char* targetType, const char* targetId, const int voteType);

/* Mencari Vote berdasarkan userId, targetType, dan targetId */
Vote* GetVote(const char* userId, const char* targetType, const char* targetId);

/* Menambahkan Vote ke dalam List */
void InsertVote(Vote* v);

/* Melakukan Upvote pada suatu POST / COMMENT */
boolean UpVote(const char* targetType, const char* postId, const char* targetId);

/* Melakukan Downvote pada suatu POST / COMMENT */
boolean DownVote(const char* targetType, const char* postId, const char* targetId);

/* Membatalkan Upvote / Downvote pada suatu POST / COMMENT */
boolean UndoVote(const char* targetType, const char* postId, const char* targetId);

/* Mengecek apakah User melakukan vote pada POST / COMMENT miliknya sendiri */
boolean IsSelfVote(const char* targetType, const char* postId, const char* targetId);

/* Menghapus Upvote / Downvote pada suatu POST / COMMENT */
boolean RemoveVote(const char* userId, const char* targetType, const char* targetId);

/* Menghapus semua vote untuk target tertentu */
void RemoveVotesByTarget(const char* targetType, const char* targetId);

/* Mengecek apakah User sudah melakukan Vote pada suatu POST / COMMENT */
boolean HasVoted(const char* userId, const char* targetType, const char* targetId);

#endif
