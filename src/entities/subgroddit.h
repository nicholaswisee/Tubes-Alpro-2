// #ifndef SUBGRODDIT_H
// #define SUBGRODDIT_H

// #include "../adt/list.h"

// typedef struct {
//     char subgrodditId[15];   // contoh: "S001"
//     char name[53];           // "r/something"
//     List posts;              // list of Post* (void*)
// } Subgroddit;

// // Membuat subgroddit baru
// Subgroddit* CreateSubgroddit(const char* id, const char* name);

// // Mencari subgroddit berdasarkan nama ("r/xxx")
// Subgroddit* FindSubgroddit(List* subgroddits, const char* name);

// // Menambahkan subgroddit ke list global
// void InsertSubgroddit(List* subgroddits, Subgroddit* s);

// // Menghapus subgroddit berdasarkan nama
// // Return true jika berhasil
// boolean DeleteSubgroddit(List* subgroddits, const char* name);

// // Melakukan cek apakah subgroddit dengan nama tertentu ada
// boolean SubgrodditExists(List* subgroddits, const char* name);

// #endif
