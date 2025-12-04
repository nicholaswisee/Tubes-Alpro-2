#include "../adt/main.h"

void ShowMenu() {
    printf("General\n");
    printf("HELP: Menampilkan seluruh daftar perintah.\n");
    printf("QUIT: Keluar dari Groddit.\n\n");

    printf("Auth\n");
    printf("REGISTER: Membuat akun baru dengan username unik.\n");
    printf("LOGIN: Masuk ke akun pengguna.\n");
    printf("LOGOUT: Keluar dari akun yang sedang aktif.\n\n");

    printf("Profile\n");
    printf("PROFILE [USERNAME]: Menampilkan profil lengkap pengguna.\n\n");

    printf("Subgroddit\n");
    printf("CREATE_SUBGRODDIT [NAME]: Membuat subgroddit baru.\n");
    printf("VIEW_SUBGRODDIT [NAME] [MODE] [ORDER]: Menampilkan daftar post pada subgroddit.\n\n");

    printf("Post\n");
    printf("POST: Membuat postingan baru.\n");
    printf("VIEW_POST [POST_ID]: Menampilkan detail sebuah postingan.\n");
    printf("DELETE_POST [POST_ID]: Menghapus postingan milik sendiri.\n\n");

    printf("Comment & Reply\n");
    printf("COMMENT [POST_ID] [COMMENT_ID]: Menambahkan komentar atau membalas komentar.\n");
    printf("DELETE_COMMENT  [POST_ID] [COMMENT_ID]: Menghapus komentar milik sendiri beserta seluruh reply.\n\n");

    printf("Voting Post\n");
    printf("UPVOTE_POST [POST_ID]: Memberikan upvote pada post.\n");
    printf("DOWNVOTE_POST [POST_ID]: Memberikan downvote pada post.\n");
    printf("UNDO_VOTE_POST [POST_ID]: Membatalkan vote pada post.\n\n");

    printf("Voting Comment\n");
    printf("UPVOTE_COMMENT [POST_ID] [COMMENT_ID]: Memberikan upvote pada komentar.\n");
    printf("DOWNVOTE_COMMENT [POST_ID] [COMMENT_ID]: Memberikan downvote pada komentar.\n");
    printf("UNDO_VOTE_COMMENT [POST_ID] [COMMENT_ID]: Membatalkan vote pada komentar.\n\n");

    printf("Social\n");
    printf("FOLLOW [USERNAME]: Mengikuti pengguna lain.\n");
    printf("UNFOLLOW [USERNAME]: Berhenti mengikuti pengguna yang sebelumnya diikuti.\n");
    printf("FOLLOWERS [USERNAME]: Menampilkan daftar pengikut.\n");
    printf("FOLLOWING [USERNAME]: Menampilkan daftar user yang diikuti.\n\n");

    printf("Save & Load\n");
    printf("SAVE: Menyimpan seluruh state program.\n");
    printf("LOAD: Memuat state program dari folder konfigurasi.\n\n");

    // Bonus
    printf("Bonus\n");
    // printf("SHOW_FEED [LATEST/NEWEST] [LIMIT]: Menampilkan feed dari user yang diikuti.\n");
    // printf("TRENDING [SUBGRODDIT] [TIME] [HOUR/MINUTE/SECOND]: Menampilkan analisis keyword tren pada
    // subgroddit.\n"); printf("SEARCH_USER [USERNAME_PREFIX]: Mencari user berdasarkan prefix.\n"); printf("SEARCH_POST
    // [POST_PREFIX]: Mencari post berdasarkan prefix.\n"); printf("SEARCH_SUBGRODDIT [SUBGRODDIT_PREFIX]: Mencari
    // subgroddit berdasarkan prefix.\n");
    printf("FRIEND_RECOMMENDATION: Memberikan rekomendasi user untuk di-follow.\n\n");
}
