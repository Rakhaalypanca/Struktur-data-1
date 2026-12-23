#ifndef TIPEB_H
#define TIPEB_H

#include <iostream>
#include <string>
using namespace std;

// MLL Tipe B: Parent = Ancaman, Child = Aset, Relasi = Insiden
// Catatan input: ketik tanpa spasi (contoh: SQL_Injection)

/* ---------- Tipe data ---------- */
struct Ancaman { string id, nama; int risiko; };
struct Aset    { string id, layanan; int pengguna; };
struct Insiden { string status; float jam; };

typedef struct ElmAncaman *adrAncaman;
typedef struct ElmAset *adrAset;
typedef struct ElmInsiden *adrInsiden;

struct ElmAncaman { Ancaman info; adrAncaman next; };
struct ElmAset    { Aset info;    adrAset next; };
struct ElmInsiden {
    Insiden info;
    adrAncaman ancaman;   // pointer ke parent
    adrAset aset;         // pointer ke child
    adrInsiden next;
};

struct ListAncaman { adrAncaman first; };
struct ListAset    { adrAset first; };
struct ListInsiden { adrInsiden first; };

/* ---------- Deklarasi fungsi ---------- */
// Membuat element
adrAncaman createElmAncaman(Ancaman x);
adrAset createElmAset(Aset x);
adrInsiden createElmInsiden(Insiden x, adrAncaman p, adrAset c);

// Insert last (a, b, c)
void insertLastAncaman(ListAncaman &L, adrAncaman p);
void insertLastAset(ListAset &L, adrAset c);
void insertLastInsiden(ListInsiden &L, adrInsiden r);

// Find (g, h, i)
adrAncaman findAncaman(ListAncaman L, string id);
adrAset findAset(ListAset L, string id);
adrInsiden findInsiden(ListInsiden L, adrAncaman p, adrAset c);

// Delete (d, e, f)
int hapusInsiden(ListInsiden &L, adrAncaman p, adrAset c);
int deleteAncaman(ListAncaman &L, ListInsiden &LI, adrAncaman p);
int deleteAset(ListAset &L, ListInsiden &LI, adrAset c);

// Show (j, k, l) dan bantuan
void showAllAncaman(ListAncaman L);
void showAllAset(ListAset L);
void showAsetOfAncaman(ListInsiden L, adrAncaman p);
void showAllInsiden(ListInsiden L);

// Input angka dengan batas
int inputAngka(string pesan, int min, int max);

// Progress 2: show (m, n, o) dan count (p)
void showAncamanOfAset(ListInsiden L, adrAset c);
void showAncamanDanAset(ListAncaman LA, ListInsiden LI);
void showAsetDanAncaman(ListAset LS, ListInsiden LI);
int countAsetOfAncaman(ListInsiden L, adrAncaman p);

// Progress 3: count (q, r, s) dan edit relasi (t)
int countAncamanOfAset(ListInsiden L, adrAset c);
int countAsetTanpaAncaman(ListAset LS, ListInsiden LI);
int countAncamanTanpaAset(ListAncaman LA, ListInsiden LI);
int gantiAsetInsiden(ListInsiden &L, adrAncaman p, adrAset cLama, adrAset cBaru);
int gantiAncamanInsiden(ListInsiden &L, adrAncaman pLama, adrAncaman pBaru, adrAset c);

#endif
