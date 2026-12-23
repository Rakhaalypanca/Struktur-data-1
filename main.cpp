#include "tubes.h"

/* ---------- Main ---------- */
int main() {
    ListAncaman LA; ListAset LS; ListInsiden LI;
    LA.first = NULL; LS.first = NULL; LI.first = NULL;

    int pilih;
    string ida, ids;
    adrAncaman p;
    adrAset c;
    Ancaman a;
    Aset s;
    Insiden i;

    do {
        cout << "\n===== MLL TIPE B: INSIDEN KEAMANAN SIBER =====\n"
             << " 1. Tambah ancaman        2. Tambah aset        3. Tambah insiden\n"
             << " 4. Hapus ancaman         5. Hapus aset         6. Hapus insiden\n"
             << " 7. Cari ancaman          8. Cari aset          9. Cari relasi\n"
             << "10. Tampil semua ancaman 11. Tampil semua aset 12. Tampil aset dari ancaman\n"
             << "13. Tampil semua insiden 14. Isi data contoh    15. Ancaman dari aset (m)\n"
             << "16. Ancaman + Aset (n)   17. Aset + Ancaman (o) 18. Hitung Aset Ancaman (p)\n"
             << "19. Hitung ancaman aset (q) 20. Aset tanpa ancaman (r)\n"
             << "21. Ancaman tanpa aset (s)  22. Edit relasi (t)\n"
             << " 0. Keluar\n";
        pilih = inputAngka("Pilih: ", 0, 22);

        if (pilih == 1) {
            cout << "ID ancaman: "; cin >> a.id;
            if (findAncaman(LA, a.id) != NULL) cout << "Gagal: ID sudah ada\n";
            else {
                cout << "Nama ancaman: "; cin >> a.nama;
                a.risiko = inputAngka("Risiko (1-10): ", 1, 10);
                insertLastAncaman(LA, createElmAncaman(a));
                cout << "Berhasil\n";
            }
        } else if (pilih == 2) {
            cout << "ID aset: "; cin >> s.id;
            if (findAset(LS, s.id) != NULL) cout << "Gagal: ID sudah ada\n";
            else {
                cout << "Nama layanan: "; cin >> s.layanan;
                s.pengguna = inputAngka("Jumlah pengguna: ", 0, 100000000);
                insertLastAset(LS, createElmAset(s));
                cout << "Berhasil\n";
            }
        } else if (pilih == 3) {
            cout << "ID ancaman: "; cin >> ida; p = findAncaman(LA, ida);
            cout << "ID aset: ";    cin >> ids; c = findAset(LS, ids);
            if (p == NULL || c == NULL) cout << "Gagal: ancaman atau aset tidak ditemukan\n";
            else if (findInsiden(LI, p, c) != NULL) cout << "Gagal: relasi sudah ada\n";
            else {
                cout << "Status (Open/InProgress/Mitigated): "; cin >> i.status;
                cout << "Waktu penanganan (jam): "; cin >> i.jam;
                if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); i.jam = 0; }
                insertLastInsiden(LI, createElmInsiden(i, p, c));
                cout << "Berhasil\n";
            }
        } else if (pilih == 4) {
            cout << "ID ancaman: "; cin >> ida; p = findAncaman(LA, ida);
            if (p == NULL) cout << "Gagal: ancaman tidak ditemukan\n";
            else cout << "Berhasil, " << deleteAncaman(LA, LI, p) << " insiden ikut dihapus\n";
        } else if (pilih == 5) {
            cout << "ID aset: "; cin >> ids; c = findAset(LS, ids);
            if (c == NULL) cout << "Gagal: aset tidak ditemukan\n";
            else cout << "Berhasil, " << deleteAset(LS, LI, c) << " insiden ikut dihapus\n";
        } else if (pilih == 6) {
            cout << "ID ancaman: "; cin >> ida; p = findAncaman(LA, ida);
            cout << "ID aset: ";    cin >> ids; c = findAset(LS, ids);
            if (p == NULL || c == NULL) cout << "Gagal: ancaman atau aset tidak ditemukan\n";
            else if (hapusInsiden(LI, p, c) == 0) cout << "Gagal: relasi tidak ada\n";
            else cout << "Berhasil, ancaman dan aset tetap ada\n";
        } else if (pilih == 7) {
            cout << "ID ancaman: "; cin >> ida; p = findAncaman(LA, ida);
            if (p == NULL) cout << "Tidak ditemukan\n";
            else cout << p->info.id << " | " << p->info.nama << " | risiko " << p->info.risiko << endl;
        } else if (pilih == 8) {
            cout << "ID aset: "; cin >> ids; c = findAset(LS, ids);
            if (c == NULL) cout << "Tidak ditemukan\n";
            else cout << c->info.id << " | " << c->info.layanan << " | " << c->info.pengguna << " pengguna\n";
        } else if (pilih == 9) {
            cout << "ID ancaman: "; cin >> ida; p = findAncaman(LA, ida);
            cout << "ID aset: ";    cin >> ids; c = findAset(LS, ids);
            if (p == NULL || c == NULL) cout << "Ancaman atau aset tidak ditemukan\n";
            else if (findInsiden(LI, p, c) == NULL) cout << "Tidak ada relasi\n";
            else cout << "Ada relasi\n";
        } else if (pilih == 10) {
            showAllAncaman(LA);
        } else if (pilih == 11) {
            showAllAset(LS);
        } else if (pilih == 12) {
            cout << "ID ancaman: "; cin >> ida; p = findAncaman(LA, ida);
            if (p == NULL) cout << "Ancaman tidak ditemukan\n";
            else showAsetOfAncaman(LI, p);
        } else if (pilih == 13) {
            showAllInsiden(LI);
        } else if (pilih == 15) {
            cout << "ID aset: "; cin >> ids; c = findAset(LS, ids);
            if (c == NULL) cout << "Aset tidak ditemukan\n";
            else showAncamanOfAset(LI, c);
        } else if (pilih == 16) {
            showAncamanDanAset(LA, LI);
        } else if (pilih == 17) {
            showAsetDanAncaman(LS, LI);
        } else if (pilih == 18) {
            cout << "ID ancaman: "; cin >> ida; p = findAncaman(LA, ida);
            if (p == NULL) cout << "Ancaman tidak ditemukan\n";
            else cout << "Jumlah aset terdampak: " << countAsetOfAncaman(LI, p) << endl;
        } else if (pilih == 19) {
            cout << "ID aset: "; cin >> ids; c = findAset(LS, ids);
            if (c == NULL) cout << "Aset tidak ditemukan\n";
            else cout << "Jumlah ancaman pada aset: " << countAncamanOfAset(LI, c) << endl;
        } else if (pilih == 20) {
            cout << "Jumlah aset tanpa ancaman: " << countAsetTanpaAncaman(LS, LI) << endl;
        } else if (pilih == 21) {
            cout << "Jumlah ancaman tanpa aset terdampak: " << countAncamanTanpaAset(LA, LI) << endl;
        } else if (pilih == 22) {
            cout << "1. Ganti aset dari ancaman tertentu\n2. Ganti ancaman dari aset tertentu\n";
            int mode = inputAngka("Pilih (1/2): ", 1, 2);
            int hasil;
            string idb;
            adrAset cBaru;
            adrAncaman pBaru;
            if (mode == 1) {
                cout << "ID ancaman: ";   cin >> ida; p = findAncaman(LA, ida);
                cout << "ID aset lama: "; cin >> ids; c = findAset(LS, ids);
                cout << "ID aset baru: "; cin >> idb; cBaru = findAset(LS, idb);
                if (p == NULL || c == NULL || cBaru == NULL) cout << "Gagal: data tidak ditemukan\n";
                else {
                    hasil = gantiAsetInsiden(LI, p, c, cBaru);
                    if (hasil == 0) cout << "Berhasil: aset pada insiden diganti\n";
                    else if (hasil == 1) cout << "Gagal: relasi lama tidak ada\n";
                    else cout << "Gagal: relasi baru sudah ada\n";
                }
            } else {
                cout << "ID aset: ";          cin >> ids; c = findAset(LS, ids);
                cout << "ID ancaman lama: ";  cin >> ida; p = findAncaman(LA, ida);
                cout << "ID ancaman baru: ";  cin >> idb; pBaru = findAncaman(LA, idb);
                if (p == NULL || c == NULL || pBaru == NULL) cout << "Gagal: data tidak ditemukan\n";
                else {
                    hasil = gantiAncamanInsiden(LI, p, pBaru, c);
                    if (hasil == 0) cout << "Berhasil: ancaman pada insiden diganti\n";
                    else if (hasil == 1) cout << "Gagal: relasi lama tidak ada\n";
                    else cout << "Gagal: relasi baru sudah ada\n";
                }
            }
        } else if (pilih == 14) {
            if (LA.first != NULL || LS.first != NULL) cout << "Kosongkan data dulu (hanya untuk list kosong)\n";
            else {
                insertLastAncaman(LA, createElmAncaman({"CVE-2024-01", "SQL_Injection", 9}));
                insertLastAncaman(LA, createElmAncaman({"CVE-2025-14", "LockBit_Ransom", 10}));
                insertLastAncaman(LA, createElmAncaman({"THR-2026-03", "SYN_Flood_DDoS", 7}));
                insertLastAset(LS, createElmAset({"SRV-01", "Portal_Akademik", 12500}));
                insertLastAset(LS, createElmAset({"SRV-02", "DB_Keuangan", 450}));
                insertLastAset(LS, createElmAset({"SRV-03", "Gateway_API", 8200}));
                insertLastInsiden(LI, createElmInsiden({"Mitigated", 3.5f}, findAncaman(LA, "CVE-2024-01"), findAset(LS, "SRV-01")));
                insertLastInsiden(LI, createElmInsiden({"InProgress", 1.5f}, findAncaman(LA, "CVE-2025-14"), findAset(LS, "SRV-03")));
                insertLastInsiden(LI, createElmInsiden({"Open", 0.5f}, findAncaman(LA, "THR-2026-03"), findAset(LS, "SRV-03")));
                cout << "Data contoh dimuat\n";
            }
        }
    } while (pilih != 0);

    cout << "Program selesai\n";
    return 0;
}
