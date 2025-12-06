#include "../adt/main.h"

void ShowFeed(const char state[], const char limit[]) {
    // cari following
    // kalau null, nampilin pesan belum ikutin siapapun

    // dari following, nampilin post terbaru dari account yg di follow

    // build array
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    char currTime[72];
    sprintf(currTime, "%02d-%02d-%04d %02d:%02d:%02d", t->tm_mday, t->tm_mon + 1, t->tm_year + 1900, t->tm_hour,
            t->tm_min, t->tm_sec);
    Post* arrPost[1000];
    unsigned long arrTime[1000];
    // cari index user sekarang di socList
    int currUserIdx = findSocialUserIndex(currentUser.user_id);

    // building data
    Address currUserFollow = (Address)socList.follow[currUserIdx].head;
    if (currUserFollow == NULL) {
        printf("Feed kosong. Kamu belum mengikuti siapapun.\n");
        return;
    }
    int idx = 0;
    while (currUserFollow != NULL) // loop seluruh following user
    {
        User* followedUser = (User*)currUserFollow->info;
        // Masukin semua post dari following ke array
        Address currPost = posts.head;
        while (currPost != NULL) {
            Post* p = (Post*)currPost->info;
            if (StrCmp(p->authorId, followedUser->user_id)) {
                arrPost[idx] = p;
                arrTime[idx] = DateDiff(currTime, p->createdAt);
                idx++;
                if (idx >= 1000)
                    break;
            }
            currPost = currPost->next;
        }
        currUserFollow = currUserFollow->next; // lanjut ke user selanjutnya
    }

    // Heap algoritm
    if (StrCmp(state, "LATEST")) {
        HeapSortAsc(arrPost, arrTime, idx);
        printf("═════════════════════════════════════════════════\n");
        printf("📰  Feed: %s (sorted by LATEST — newest first)\n", currentUser.username);
        printf("═════════════════════════════════════════════════\n");

    } else if (StrCmp(state, "NEWEST")) {
        HeapSortDsc(arrPost, arrTime, idx);
        printf("═════════════════════════════════════════════════\n");
        printf("📰  Feed: %s (sorted by NEWEST — latest first)\n", currentUser.username);
        printf("═════════════════════════════════════════════════\n");

    } else {
        PrintError("[ERROR] : Attribut tidak ditekahui.\n");
        printf("Gunakan LATEST untuk melihat postingan paling baru\n");
        printf("Gunakan NEWEST untuk melihat postingan paling lama\n");
        return;
    }
    // Printing
    int show = 0;
    if (limit[0] == '\0')
        show = idx;
    else
        show = StrToInt(limit);
    for (int i = 0; i < show; i++) {
        printf("%d. [%s] %s (%s) - oleh %s\n", i + 1, arrPost[i]->postId, arrPost[i]->title, arrPost[i]->createdAt,
               FindUsernameById(arrPost[i]->authorId));
    }
    printf("═════════════════════════════════════════════════\n");
    printf("Gunakan VIEW_POST <ID> untuk melihat detail postingan.\n");
}
void HeapifyMax(Post* arrPost[], unsigned long arrTime[], int n, int i) {
    while (1) {
        int largest = i;       // simpan index largest
        int left = 2 * i + 1;  // indeks node left
        int right = 2 * i + 2; // indeks node right

        if (left < n && arrTime[left] > arrTime[largest]) // kalau kiri > i
            largest = left;                               // indeks largest kiri

        if (right < n && arrTime[right] > arrTime[largest]) // kalau kanan > kiri
            largest = right;                                // indeks largest kanan

        if (largest == i) // kalau dari awal i > kanan dan kiri
            break;

        // Swapp
        unsigned long tempTime = arrTime[i];
        arrTime[i] = arrTime[largest];
        arrTime[largest] = tempTime;

        Post* tempPost = arrPost[i];
        arrPost[i] = arrPost[largest];
        arrPost[largest] = tempPost;

        i = largest;
        // Loop untuk lihat kebawahnya.
    }
}
void HeapifyMin(Post* arrPost[], unsigned long arrTime[], int n, int i) {
    while (1) {
        int smallest = i;      // simpan index smallest
        int left = 2 * i + 1;  // indeks node left
        int right = 2 * i + 2; // indeks node right

        if (left < n && arrTime[left] < arrTime[smallest]) // kalau kiri < i
            smallest = left;                               // indeks smallest kiri

        if (right < n && arrTime[right] < arrTime[smallest]) // kalau kanan < kiri
            smallest = right;                                // indeks smallest kanan

        if (smallest == i) // kalau dari awal i < kanan dan kiri
            break;

        // Swapp
        unsigned long tempTime = arrTime[i];
        arrTime[i] = arrTime[smallest];
        arrTime[smallest] = tempTime;

        Post* tempPost = arrPost[i];
        arrPost[i] = arrPost[smallest];
        arrPost[smallest] = tempPost;

        i = smallest;
        // Loop untuk lihat kebawahnya.
    }
}
void BuildMaxHeap(Post* arrPost[], unsigned long arrTime[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        HeapifyMax(arrPost, arrTime, n, i);
    }
}
void BuildMinHeap(Post* arrPost[], unsigned long arrTime[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        HeapifyMin(arrPost, arrTime, n, i);
    }
}
void HeapSortAsc(Post* arrPost[], unsigned long arrTime[], int n) {
    BuildMaxHeap(arrPost, arrTime, n); // build max Heap dulu

    for (int i = n - 1; i > 0; i--) {
        // swap root (max) ke posisi akhir
        unsigned long tempTime = arrTime[0];
        arrTime[0] = arrTime[i];
        arrTime[i] = tempTime;

        Post* tempPost = arrPost[0];
        arrPost[0] = arrPost[i];
        arrPost[i] = tempPost;

        // heapify root
        HeapifyMax(arrPost, arrTime, i, 0);
    }
}
void HeapSortDsc(Post* arrPost[], unsigned long arrTime[], int n) {
    BuildMinHeap(arrPost, arrTime, n); // build min Heap dulu
    for (int i = n - 1; i > 0; i--) {
        // swap root (max) ke posisi akhir
        unsigned long tempTime = arrTime[0];
        arrTime[0] = arrTime[i];
        arrTime[i] = tempTime;

        Post* tempPost = arrPost[0];
        arrPost[0] = arrPost[i];
        arrPost[i] = tempPost;

        // heapify root
        HeapifyMin(arrPost, arrTime, i, 0);
    }
}
