#ifndef POST_H
#define POST_H

typedef struct {
    char postId[5];
    char subgrodditId[256];
    char authorId[256];
    char title[256];
    char content[1024];
    char createdAt[32]; // YYYY-MM-DD HH:MM:SS
    int upVotes;
    int downVotes;
} Post;

extern List posts;

/* Membuat Post baru */
Post* CreatePost(const char* postId, const char* subgrodditId, const char* authorId, const char* title,
                 const char* content);

/* Mencari Post berdasarkan postId */
Post* GetPostById(const char* postId);

/* Mencari Post berdasarkan title */
Post* GetPostByTitle(const char* title);

/* Melakukan input data POST */
void InputPost();

/* Menambahkan Post ke dalam List */
void InsertPost(Post* p);

/* Menampilkan Post berdasarkan postId */
void ViewPost(const char* postId);

/* Menghapus Post berdasarkan postId */
boolean DeletePost(const char* postId);

/* Mengecek apakah Post ada pada List atau tidak */
boolean PostExists(const char* postId);

#endif
