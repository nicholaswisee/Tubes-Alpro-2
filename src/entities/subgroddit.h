// #ifndef SUBGRODDIT_H
// #define SUBGRODDIT_H

#include "../adt/main.h"

typedef struct {
    char subgrodditId[15];   // contoh: "S001"
    char name[53];           // "r/something"
    List posts;              // list of Post* (void*)
} Subgroddit;

extern List subgroddits;

// // Membuat subgroddit baru
// Subgroddit* CreateSubgroddit(const char* id, const char* name);

// Mencari subgroddit berdasarkan nama ("r/xxx")
Subgroddit* FindSubgroddit(const char* name);

// Mencari subgroddit berdasarkan ID
Subgroddit* GetSubgrodditById(const char* id);

// Menambahkan subgroddit ke list global
void InsertSubgroddit(Subgroddit* s);

// Menghapus subgroddit berdasarkan nama
// Return true jika berhasil
boolean DeleteSubgroddit(const char* name);

// Melakukan cek apakah subgroddit dengan nama tertentu ada
boolean SubgrodditExists(const char* name);

// #endif
