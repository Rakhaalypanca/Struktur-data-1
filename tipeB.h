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

/* ---------- Progress 3: q, r, s, t ---------- */
// q: count jumlah ancaman yang menyerang aset tertentu
int countAncamanOfAset(ListInsiden L, adrAset c) {
    int n = 0;
    for (adrInsiden r = L.first; r != NULL; r = r->next)
        if (r->aset == c) n++;
    return n;
}
// r: count aset yang tidak memiliki ancaman
int countAsetTanpaAncaman(ListAset LS, ListInsiden LI) {
    int n = 0;
    for (adrAset c = LS.first; c != NULL; c = c->next)
        if (countAncamanOfAset(LI, c) == 0) n++;
    return n;
}
// s: count ancaman yang tidak memiliki aset terdampak
int countAncamanTanpaAset(ListAncaman LA, ListInsiden LI) {
    int n = 0;
    for (adrAncaman p = LA.first; p != NULL; p = p->next)
        if (countAsetOfAncaman(LI, p) == 0) n++;
    return n;
}
// t1: ganti aset dari ancaman tertentu (pointer child diubah)
// hasil: 0 = berhasil, 1 = relasi lama tidak ada, 2 = relasi baru sudah ada
int gantiAsetInsiden(ListInsiden &L, adrAncaman p, adrAset cLama, adrAset cBaru) {
    adrInsiden r = findInsiden(L, p, cLama);
    if (r == NULL) return 1;
    if (findInsiden(L, p, cBaru) != NULL) return 2;
    r->aset = cBaru;
    return 0;
}
// t2: ganti ancaman dari aset tertentu (pointer parent diubah)
// hasil: 0 = berhasil, 1 = relasi lama tidak ada, 2 = relasi baru sudah ada
int gantiAncamanInsiden(ListInsiden &L, adrAncaman pLama, adrAncaman pBaru, adrAset c) {
    adrInsiden r = findInsiden(L, pLama, c);
    if (r == NULL) return 1;
    if (findInsiden(L, pBaru, c) != NULL) return 2;
    r->ancaman = pBaru;
    return 0;
}

#endif
