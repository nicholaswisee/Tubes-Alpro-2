#ifndef SUBGRODDIT_H
#define SUBGRODDIT_H

typedef struct {
    char subgrodditId[16]; // contoh: "S001"
    char name[53];         // "r/something"
    List posts;            // list of Post* (void*)
} Subgroddit;

extern List subgroddits;

// Membuat subgroddit baru
Subgroddit* CreateSubgroddit(const char* id, const char* name);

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

// Command handler untuk membuat subgroddit baru
void CreateSubgrodditCommand(const char* name);

// Melihat seluruh postingan yang terdapat pada suatu subgroddit tertentu
void ViewSubgroddit(const char* name, const char* mode, const char* order);

// Mencari Nama subgroddit dari Id
char* FindSubgrodditNameById(char id[]);

#endif
