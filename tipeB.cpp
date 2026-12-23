#include "tubes.h"

/* ---------- Membuat element ---------- */
adrAncaman createElmAncaman(Ancaman x) {
    adrAncaman p = new ElmAncaman;
    p->info = x;
    p->next = NULL;
    return p;
}
adrAset createElmAset(Aset x) {
    adrAset c = new ElmAset;
    c->info = x;
    c->next = NULL;
    return c;
}
adrInsiden createElmInsiden(Insiden x, adrAncaman p, adrAset c) {
    adrInsiden r = new ElmInsiden;
    r->info = x;
    r->ancaman = p;
    r->aset = c;
    r->next = NULL;
    return r;
}

/* ---------- Insert last (a, b, c) ---------- */
void insertLastAncaman(ListAncaman &L, adrAncaman p) {
    if (L.first == NULL) L.first = p;
    else {
        adrAncaman q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}
void insertLastAset(ListAset &L, adrAset c) {
    if (L.first == NULL) L.first = c;
    else {
        adrAset q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = c;
    }
}
void insertLastInsiden(ListInsiden &L, adrInsiden r) {
    if (L.first == NULL) L.first = r;
    else {
        adrInsiden q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = r;
    }
}

/* ---------- Find (g, h, i) ---------- */
adrAncaman findAncaman(ListAncaman L, string id) {
    adrAncaman p = L.first;
    while (p != NULL && p->info.id != id) p = p->next;
    return p;
}
adrAset findAset(ListAset L, string id) {
    adrAset c = L.first;
    while (c != NULL && c->info.id != id) c = c->next;
    return c;
}
adrInsiden findInsiden(ListInsiden L, adrAncaman p, adrAset c) {
    adrInsiden r = L.first;
    while (r != NULL && !(r->ancaman == p && r->aset == c)) r = r->next;
    return r;
}

/* ---------- Delete (d, e, f) ---------- */
// Hapus insiden yang cocok. p = NULL berarti "semua ancaman", c = NULL berarti "semua aset".
// d: hapusInsiden(LI, p, NULL)   e: hapusInsiden(LI, NULL, c)   f: hapusInsiden(LI, p, c)
int hapusInsiden(ListInsiden &L, adrAncaman p, adrAset c) {
    int n = 0;
    adrInsiden r = L.first, prev = NULL;
    while (r != NULL) {
        adrInsiden nxt = r->next;
        if ((p == NULL || r->ancaman == p) && (c == NULL || r->aset == c)) {
            if (prev == NULL) L.first = nxt;
            else prev->next = nxt;
            delete r;
            n++;
        } else {
            prev = r;
        }
        r = nxt;
    }
    return n;
}
// d: hapus ancaman dari list, insiden yang menunjuknya dihapus dulu
int deleteAncaman(ListAncaman &L, ListInsiden &LI, adrAncaman p) {
    int n = hapusInsiden(LI, p, NULL);
    if (L.first == p) L.first = p->next;
    else {
        adrAncaman prev = L.first;
        while (prev->next != p) prev = prev->next;
        prev->next = p->next;
    }
    delete p;
    return n;
}
// e: hapus aset dari list, insiden yang menunjuknya dihapus dulu
int deleteAset(ListAset &L, ListInsiden &LI, adrAset c) {
    int n = hapusInsiden(LI, NULL, c);
    if (L.first == c) L.first = c->next;
    else {
        adrAset prev = L.first;
        while (prev->next != c) prev = prev->next;
        prev->next = c->next;
    }
    delete c;
    return n;
}

/* ---------- Show (j, k, l, + semua insiden) ---------- */
void showAllAncaman(ListAncaman L) {
    if (L.first == NULL) cout << "ListAncaman kosong\n";
    for (adrAncaman p = L.first; p != NULL; p = p->next)
        cout << p->info.id << " | " << p->info.nama << " | risiko " << p->info.risiko << endl;
}
void showAllAset(ListAset L) {
    if (L.first == NULL) cout << "ListAset kosong\n";
    for (adrAset c = L.first; c != NULL; c = c->next)
        cout << c->info.id << " | " << c->info.layanan << " | " << c->info.pengguna << " pengguna\n";
}
void showAsetOfAncaman(ListInsiden L, adrAncaman p) {
    int n = 0;
    for (adrInsiden r = L.first; r != NULL; r = r->next)
        if (r->ancaman == p) {
            cout << r->aset->info.id << " | " << r->aset->info.layanan << " | "
                 << r->info.status << " | " << r->info.jam << " jam\n";
            n++;
        }
    cout << "Jumlah aset terdampak: " << n << endl;
}
void showAllInsiden(ListInsiden L) {
    if (L.first == NULL) cout << "ListInsiden kosong\n";
    for (adrInsiden r = L.first; r != NULL; r = r->next)
        cout << r->ancaman->info.id << " -> " << r->aset->info.id << " | "
             << r->info.status << " | " << r->info.jam << " jam\n";
}

/* ---------- Input angka dengan batas ---------- */
int inputAngka(string pesan, int min, int max) {
    int x;
    cout << pesan;
    cin >> x;
    while (cin.fail() || x < min || x > max) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Masukkan angka " << min << " sampai " << max << ": ";
        cin >> x;
    }
    return x;
}

/* ---------- Progress 2: m, n, o, p ---------- */
// m: show ancaman yang menyerang aset tertentu
void showAncamanOfAset(ListInsiden L, adrAset c) {
    int n = 0;
    for (adrInsiden r = L.first; r != NULL; r = r->next)
        if (r->aset == c) {
            cout << r->ancaman->info.id << " | " << r->ancaman->info.nama << " | risiko "
                 << r->ancaman->info.risiko << " | " << r->info.status << " | "
                 << r->info.jam << " jam\n";
            n++;
        }
    cout << "Jumlah ancaman: " << n << endl;
}
// n: show setiap ancaman beserta aset yang berelasi dan info insidennya
void showAncamanDanAset(ListAncaman LA, ListInsiden LI) {
    if (LA.first == NULL) cout << "ListAncaman kosong\n";
    for (adrAncaman p = LA.first; p != NULL; p = p->next) {
        cout << p->info.id << " | " << p->info.nama << " | risiko " << p->info.risiko << endl;
        int n = 0;
        for (adrInsiden r = LI.first; r != NULL; r = r->next)
            if (r->ancaman == p) {
                cout << "    -> " << r->aset->info.id << " | " << r->aset->info.layanan << " | "
                     << r->info.status << " | " << r->info.jam << " jam\n";
                n++;
            }
        if (n == 0) cout << "    (belum ada aset terdampak)\n";
    }
}
// o: show setiap aset beserta ancaman yang berelasi dan info insidennya
void showAsetDanAncaman(ListAset LS, ListInsiden LI) {
    if (LS.first == NULL) cout << "ListAset kosong\n";
    for (adrAset c = LS.first; c != NULL; c = c->next) {
        cout << c->info.id << " | " << c->info.layanan << " | " << c->info.pengguna << " pengguna\n";
        int n = 0;
        for (adrInsiden r = LI.first; r != NULL; r = r->next)
            if (r->aset == c) {
                cout << "    <- " << r->ancaman->info.id << " | " << r->ancaman->info.nama << " | "
                     << r->info.status << " | " << r->info.jam << " jam\n";
                n++;
            }
        if (n == 0) cout << "    (belum ada ancaman)\n";
    }
}
// p: count jumlah aset terdampak dari ancaman tertentu
int countAsetOfAncaman(ListInsiden L, adrAncaman p) {
    int n = 0;
    for (adrInsiden r = L.first; r != NULL; r = r->next)
        if (r->ancaman == p) n++;
    return n;
}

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
