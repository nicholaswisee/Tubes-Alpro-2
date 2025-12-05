#ifndef SOCIAL_H
#define SOCIAL_H
// Graph structure
typedef struct {
    char userId[MAXUSERS][8];
    List follow[MAXUSERS];
    int userCount;
} Graph;

extern Graph socList; // Graph Following

// ===== Initiate Social With all User=====
void CreateGraph();
// ===== Menambahkan user baru ke list graph =====
void CreateSocialDummy(char userId[]);

//===== Find the Index in social list by userId =====
int findSocialUserIndex(char userId[]);

// ====== usr1 Follow usr2 =====
void FollowUser(User usr1, char us[], boolean silent);

// ====== Current User Unfollow usr =====
void UnFollowUser(char username[]);

//===== Print usr Followers =====
void PrintFollowers(char username[]);

//===== Print usr Following =====
void PrintFollowing(char username[]);

//===== Check if usr1 follow usr2 =====
boolean IsFollowing(User usr1, User usr2);

//===== Count how much mutual connection with usr =====
int CountMutual(User usr);

// ===== Cari index rekomendasi dari user id =====
int findRecommendationIndex(char recIds[][8], int recCount, const char* userId);

//===== Insert Data userid dan mutual count ke dalam rec, ganti nilai terkecil =====
void insertRecommendation(char recIds[][8], int recMutual[], int* recCount, const char* userId, int mutualCount);

//===== Sort hasil rec =====
void sortRecommendations(char recIds[][8], int recMutual[], int recCount);

//===== Menampilkan 10 rekomendasi teman =====
void ShowFriendRecommendation();

//===== Hitung banyak followers dari usr =====
int CountFollowers(char userId[]);

//===== Hitung banyak following dari usr =====
int CountFollowing(char userId[]);
#endif
