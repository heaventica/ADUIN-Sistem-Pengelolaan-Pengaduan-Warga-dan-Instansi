#include <iostream>
#include "ADUIN.h"

static const string ADMIN_USERNAME = "admin";
static const string ADMIN_PASSWORD = "admin123";

static bool adalahSpasi(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f';
}

static bool adalahAngka(char c) {
    return c >= '0' && c <= '9';
}

static char hurufKecil(char c) {
    if (c >= 'A' && c <= 'Z') return (char)(c - 'A' + 'a');
    return c;
}

static string rata(const string &s, size_t lebar) {
    string hasil = s;
    while (hasil.size() < lebar) hasil += ' ';
    return hasil;
}

static string trim(const string &s) {
    size_t a = 0, b = s.size();
    while (a < b && adalahSpasi(s[a])) a++;
    while (b > a && adalahSpasi(s[b - 1])) b--;
    return s.substr(a, b - a);
}

static string kecil(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = hurufKecil(s[i]);
    return s;
}

static bool sama(const string &a, const string &b) {
    return kecil(a) == kecil(b);
}

static bool memuat(const string &teks, const string &kata) {
    return kecil(teks).find(kecil(kata)) != string::npos;
}

static string potong(const string &s, size_t n) {
    if (s.size() <= n) return s;
    return s.substr(0, n - 3) + "...";
}

static string angka(int n) {
    if (n == 0) return "0";
    bool negatif = n < 0;
    if (negatif) n = -n;
    string s = "";
    while (n > 0) {
        s = string(1, (char)('0' + n % 10)) + s;
        n /= 10;
    }
    if (negatif) s = "-" + s;
    return s;
}

static string bacaBaris(const string &prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) {
        throw 0;
    }
    return trim(s);
}

static int bacaInt(const string &prompt) {
    string s = bacaBaris(prompt);
    if (s.empty() || s.size() > 9) return -1;
    int hasil = 0;
    for (size_t i = 0; i < s.size(); i++) {
        if (!adalahAngka(s[i])) return -1;
        hasil = hasil * 10 + (s[i] - '0');
    }
    return hasil;
}

static void tekanEnter() {
    bacaBaris("\nTekan Enter untuk kembali...");
}

static void garis() {
    cout << string(95, '-') << endl;
}

static void judulMenu(const string &teks) {
    cout << endl;
    garis();
    cout << teks << endl;
    garis();
}

static void cetakHeaderInstansi() {
    cout << rata("Kode", 8) << rata("Nama Instansi", 38) << rata("Jenis", 18)
         << rata("Wilayah", 16) << "Jumlah" << endl;
    garis();
}

static void cetakBarisInstansi(adrParent P) {
    cout << rata(P->info.kodeInstansi, 8) << rata(potong(P->info.namaInstansi, 36), 38)
         << rata(potong(P->info.jenisInstansi, 16), 18) << rata(potong(P->info.wilayah, 14), 16)
         << P->info.jumlahPengaduan << endl;
}

static void cetakDetailInstansi(adrParent P) {
    cout << "Kode: " << P->info.kodeInstansi << endl;
    cout << "Nama: " << P->info.namaInstansi << endl;
    cout << "Jenis: " << P->info.jenisInstansi << endl;
    cout << "Wilayah: " << P->info.wilayah << endl;
    cout << "Jumlah pengaduan: " << P->info.jumlahPengaduan << endl;
}

static void cetakHeaderPengaduan(bool admin) {
    cout << rata("ID", 7) << rata("Judul", 32) << rata("Kategori", 14)
         << rata("Urg", 6) << rata("Tanggal", 13);
    if (admin) cout << rata("Status", 15) << "Pelapor";
    cout << endl;
    garis();
}

static void cetakBarisPengaduan(adrChild C, bool admin) {
    cout << rata(C->info.idPengaduan, 7) << rata(potong(C->info.judul, 30), 32)
         << rata(potong(C->info.kategori, 12), 14) << rata(angka(C->info.urgensi), 6)
         << rata(potong(C->info.tanggal, 12), 13);
    if (admin) cout << rata(C->info.status, 15) << potong(C->info.namaPelapor, 14);
    cout << endl;
}

static void cetakDetailPengaduan(adrChild C) {
    cout << "ID: " << C->info.idPengaduan << endl;
    cout << "Judul: " << C->info.judul << endl;
    cout << "Isi: " << C->info.isiPengaduan << endl;
    cout << "Kategori: " << C->info.kategori << endl;
    cout << "Urgensi: " << C->info.urgensi << endl;
    cout << "Tanggal: " << C->info.tanggal << endl;
    cout << "Status: " << C->info.status << endl;
    cout << "Pelapor: " << C->info.namaPelapor << endl;
}

static int cetakInstansiDariChild(ListParent LP, adrChild C, const string &awalan) {
    int n = 0;
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        if (findRelasi(P, C) != NULL) {
            n++;
            cout << awalan << P->info.namaInstansi << " (" << P->info.kodeInstansi << ")" << endl;
        }
    }
    return n;
}

static string buatIdPengaduan(ListChild LC) {
    int n = 1;
    for (adrChild C = LC.first; C != NULL; C = C->next) n++;
    while (true) {
        string id = "P";
        if (n < 10) id += "00";
        else if (n < 100) id += "0";
        id += angka(n);
        if (findChild(LC, id) == NULL) return id;
        n++;
    }
}

static int hitungMenunggu(ListChild LC) {
    int n = 0;
    for (adrChild C = LC.first; C != NULL; C = C->next) {
        if (C->info.status == STATUS_MENUNGGU) n++;
    }
    return n;
}

void createListParent(ListParent &LP) {
    LP.first = NULL;
}

void createListChild(ListChild &LC) {
    LC.first = NULL;
}

bool isEmptyParent(ListParent LP) {
    return LP.first == NULL;
}

bool isEmptyChild(ListChild LC) {
    return LC.first == NULL;
}

adrParent alokasiParent(Instansi x) {
    adrParent P = new elmParent;
    P->info = x;
    P->firstRelasi = NULL;
    P->next = NULL;
    return P;
}

adrChild alokasiChild(Pengaduan x) {
    adrChild C = new elmChild;
    C->info = x;
    C->next = NULL;
    return C;
}

adrRelasi alokasiRelasi(adrChild C) {
    adrRelasi R = new elmRelasi;
    R->child = C;
    R->next = NULL;
    return R;
}

void dealokasiParent(adrParent &P) {
    delete P;
    P = NULL;
}

void dealokasiChild(adrChild &C) {
    delete C;
    C = NULL;
}

void dealokasiRelasi(adrRelasi &R) {
    delete R;
    R = NULL;
}

bool insertParent(ListParent &LP, Instansi x) {
    if (findParent(LP, x.kodeInstansi) != NULL) return false;
    x.jumlahPengaduan = 0;
    adrParent P = alokasiParent(x);
    if (LP.first == NULL) {
        LP.first = P;
    } else {
        adrParent Q = LP.first;
        while (Q->next != NULL) Q = Q->next;
        Q->next = P;
    }
    return true;
}

bool insertChild(ListChild &LC, Pengaduan x) {
    if (findChild(LC, x.idPengaduan) != NULL) return false;
    x.status = STATUS_MENUNGGU;
    adrChild C = alokasiChild(x);
    if (LC.first == NULL) {
        LC.first = C;
    } else {
        adrChild Q = LC.first;
        while (Q->next != NULL) Q = Q->next;
        Q->next = C;
    }
    return true;
}

int insertRelasi(ListParent &LP, ListChild LC, string kodeInstansi, string idPengaduan) {
    adrParent P = findParent(LP, kodeInstansi);
    if (P == NULL) return REL_INSTANSI_TIDAK_ADA;
    adrChild C = findChild(LC, idPengaduan);
    if (C == NULL) return REL_PENGADUAN_TIDAK_ADA;
    if (C->info.status != STATUS_TERVERIFIKASI) return REL_BELUM_TERVERIFIKASI;
    if (findRelasi(P, C) != NULL) return REL_DUPLIKAT;

    adrRelasi R = alokasiRelasi(C);
    if (P->firstRelasi == NULL) {
        P->firstRelasi = R;
    } else {
        adrRelasi Q = P->firstRelasi;
        while (Q->next != NULL) Q = Q->next;
        Q->next = R;
    }
    P->info.jumlahPengaduan++;
    return REL_BERHASIL;
}

bool deleteParent(ListParent &LP, string kodeInstansi) {
    adrParent prev = NULL;
    adrParent P = LP.first;
    while (P != NULL && !sama(P->info.kodeInstansi, kodeInstansi)) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) return false;

    while (P->firstRelasi != NULL) {
        adrRelasi R = P->firstRelasi;
        P->firstRelasi = R->next;
        dealokasiRelasi(R);
    }

    if (prev == NULL) LP.first = P->next;
    else prev->next = P->next;
    P->next = NULL;
    dealokasiParent(P);
    return true;
}

bool deleteChild(ListParent &LP, ListChild &LC, string idPengaduan) {
    adrChild C = findChild(LC, idPengaduan);
    if (C == NULL) return false;

    for (adrParent P = LP.first; P != NULL; P = P->next) {
        adrRelasi prevR = NULL;
        adrRelasi R = P->firstRelasi;
        while (R != NULL && R->child != C) {
            prevR = R;
            R = R->next;
        }
        if (R != NULL) {
            if (prevR == NULL) P->firstRelasi = R->next;
            else prevR->next = R->next;
            R->next = NULL;
            dealokasiRelasi(R);
            P->info.jumlahPengaduan--;
        }
    }

    adrChild prev = NULL;
    adrChild Q = LC.first;
    while (Q != C) {
        prev = Q;
        Q = Q->next;
    }
    if (prev == NULL) LC.first = C->next;
    else prev->next = C->next;
    C->next = NULL;
    dealokasiChild(C);
    return true;
}

int deleteRelasi(ListParent &LP, string kodeInstansi, string idPengaduan) {
    adrParent P = findParent(LP, kodeInstansi);
    if (P == NULL) return REL_INSTANSI_TIDAK_ADA;

    adrRelasi prev = NULL;
    adrRelasi R = P->firstRelasi;
    while (R != NULL && !sama(R->child->info.idPengaduan, idPengaduan)) {
        prev = R;
        R = R->next;
    }
    if (R == NULL) return REL_RELASI_TIDAK_ADA;

    if (prev == NULL) P->firstRelasi = R->next;
    else prev->next = R->next;
    R->next = NULL;
    dealokasiRelasi(R);
    P->info.jumlahPengaduan--;
    return REL_BERHASIL;
}

adrParent findParent(ListParent LP, string kodeInstansi) {
    adrParent P = LP.first;
    while (P != NULL && !sama(P->info.kodeInstansi, kodeInstansi)) P = P->next;
    return P;
}

adrParent findParentByNama(ListParent LP, string namaInstansi) {
    adrParent P = LP.first;
    while (P != NULL && !memuat(P->info.namaInstansi, namaInstansi)) P = P->next;
    return P;
}

adrChild findChild(ListChild LC, string idPengaduan) {
    adrChild C = LC.first;
    while (C != NULL && !sama(C->info.idPengaduan, idPengaduan)) C = C->next;
    return C;
}

adrChild findChildByJudul(ListChild LC, string judul) {
    adrChild C = LC.first;
    while (C != NULL && !memuat(C->info.judul, judul)) C = C->next;
    return C;
}

adrRelasi findRelasi(adrParent P, adrChild C) {
    if (P == NULL || C == NULL) return NULL;
    adrRelasi R = P->firstRelasi;
    while (R != NULL && R->child != C) R = R->next;
    return R;
}

bool isRelasiAda(ListParent LP, string kodeInstansi, string idPengaduan) {
    adrParent P = findParent(LP, kodeInstansi);
    if (P == NULL) return false;
    adrRelasi R = P->firstRelasi;
    while (R != NULL) {
        if (sama(R->child->info.idPengaduan, idPengaduan)) return true;
        R = R->next;
    }
    return false;
}

void showAllParent(ListParent LP) {
    if (isEmptyParent(LP)) {
        cout << "Belum ada data instansi." << endl;
        return;
    }
    cetakHeaderInstansi();
    for (adrParent P = LP.first; P != NULL; P = P->next) cetakBarisInstansi(P);
}

void showAllChild(ListChild LC, bool tampilanPublik) {
    if (isEmptyChild(LC)) {
        cout << "Belum ada data pengaduan." << endl;
        return;
    }
    int n = 0;
    for (adrChild C = LC.first; C != NULL; C = C->next) {
        if (tampilanPublik && C->info.status != STATUS_TERVERIFIKASI) continue;
        if (n == 0) cetakHeaderPengaduan(!tampilanPublik);
        cetakBarisPengaduan(C, !tampilanPublik);
        n++;
    }
    if (n == 0) cout << "Belum ada pengaduan terverifikasi." << endl;
}

void showChildDariParent(ListParent LP, string kodeInstansi) {
    adrParent P = findParent(LP, kodeInstansi);
    if (P == NULL) {
        cout << "Instansi dengan kode " << kodeInstansi << " tidak ditemukan." << endl;
        return;
    }
    cout << "Instansi: " << P->info.namaInstansi << " (" << P->info.kodeInstansi << ")" << endl;
    if (P->firstRelasi == NULL) {
        cout << "Belum ada pengaduan pada instansi ini." << endl;
        return;
    }
    cetakHeaderPengaduan(true);
    for (adrRelasi R = P->firstRelasi; R != NULL; R = R->next) cetakBarisPengaduan(R->child, true);
}

void showParentBesertaChild(ListParent LP) {
    if (isEmptyParent(LP)) {
        cout << "Belum ada data instansi." << endl;
        return;
    }
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        cout << endl << P->info.namaInstansi << " (" << P->info.kodeInstansi << ") - "
             << countRelasiParent(P) << " pengaduan" << endl;
        if (P->firstRelasi == NULL) {
            cout << "   (belum ada pengaduan)" << endl;
        } else {
            for (adrRelasi R = P->firstRelasi; R != NULL; R = R->next) {
                cout << "   - [" << R->child->info.idPengaduan << "] " << R->child->info.judul
                     << " (" << R->child->info.kategori << ", urgensi " << R->child->info.urgensi << ")" << endl;
            }
        }
    }
}

void showChildBesertaParent(ListParent LP, ListChild LC) {
    if (isEmptyChild(LC)) {
        cout << "Belum ada data pengaduan." << endl;
        return;
    }
    for (adrChild C = LC.first; C != NULL; C = C->next) {
        cout << endl << "[" << C->info.idPengaduan << "] " << C->info.judul
             << " (" << C->info.status << ")" << endl;
        cout << "   Instansi terlapor:" << endl;
        if (cetakInstansiDariChild(LP, C, "   - ") == 0) {
            cout << "   (belum ada instansi terlapor)" << endl;
        }
    }
}

void showParentDariChild(ListParent LP, string idPengaduan) {
    int n = 0;
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        adrRelasi R = P->firstRelasi;
        while (R != NULL && !sama(R->child->info.idPengaduan, idPengaduan)) R = R->next;
        if (R != NULL) {
            if (n == 0) {
                cout << "Pengaduan [" << R->child->info.idPengaduan << "] " << R->child->info.judul
                     << " berelasi dengan:" << endl;
            }
            n++;
            cout << "   " << n << ". " << P->info.namaInstansi << " (" << P->info.kodeInstansi << ")" << endl;
        }
    }
    if (n == 0) {
        cout << "Tidak ada instansi yang berelasi dengan pengaduan " << idPengaduan << "." << endl;
    }
}

int countRelasiParent(adrParent P) {
    int n = 0;
    if (P == NULL) return 0;
    for (adrRelasi R = P->firstRelasi; R != NULL; R = R->next) n++;
    return n;
}

int countRelasiSetiapParent(ListParent LP) {
    int total = 0;
    if (isEmptyParent(LP)) {
        cout << "Belum ada data instansi." << endl;
        return 0;
    }
    cout << rata("Kode", 8) << rata("Nama Instansi", 40) << "Jumlah relasi" << endl;
    garis();
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        int n = countRelasiParent(P);
        cout << rata(P->info.kodeInstansi, 8) << rata(potong(P->info.namaInstansi, 38), 40) << n << endl;
        total += n;
    }
    return total;
}

int countRelasiChild(ListParent LP, adrChild C) {
    int n = 0;
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        if (findRelasi(P, C) != NULL) n++;
    }
    return n;
}

bool isChildBerelasi(ListParent LP, adrChild C) {
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        if (findRelasi(P, C) != NULL) return true;
    }
    return false;
}

int countChildTanpaRelasi(ListParent LP, ListChild LC) {
    int n = 0;
    for (adrChild C = LC.first; C != NULL; C = C->next) {
        if (!isChildBerelasi(LP, C)) n++;
    }
    return n;
}

void showChildTanpaRelasi(ListParent LP, ListChild LC) {
    int n = 0;
    for (adrChild C = LC.first; C != NULL; C = C->next) {
        if (!isChildBerelasi(LP, C)) {
            if (n == 0) cetakHeaderPengaduan(true);
            cetakBarisPengaduan(C, true);
            n++;
        }
    }
    if (n == 0) cout << "Semua pengaduan sudah memiliki relasi." << endl;
}

int editRelasi(ListParent &LP, ListChild LC, string kodeInstansi, string idPengaduanLama, string idPengaduanBaru) {
    adrParent P = findParent(LP, kodeInstansi);
    if (P == NULL) return REL_INSTANSI_TIDAK_ADA;

    adrRelasi R = P->firstRelasi;
    while (R != NULL && !sama(R->child->info.idPengaduan, idPengaduanLama)) R = R->next;
    if (R == NULL) return REL_RELASI_TIDAK_ADA;

    adrChild baru = findChild(LC, idPengaduanBaru);
    if (baru == NULL) return REL_PENGADUAN_TIDAK_ADA;
    if (baru->info.status != STATUS_TERVERIFIKASI) return REL_BELUM_TERVERIFIKASI;
    if (findRelasi(P, baru) != NULL) return REL_DUPLIKAT;

    R->child = baru;
    return REL_BERHASIL;
}

bool loginSimulasi(int &peran, string &kodeInstansi) {
    peran = -1;
    judulMenu("ADUIN!");
    cout << "Masuk sebagai:" << endl;
    cout << " 1. Warga" << endl;
    cout << " 2. Instansi" << endl;
    cout << " 3. Admin" << endl;
    cout << " 0. Keluar" << endl;
    int pil = bacaInt("Pilih: ");

    if (pil == 0) {
        peran = 0;
        return false;
    }
    if (pil == 1) {
        peran = PERAN_WARGA;
        return true;
    }
    if (pil == 2) {
        string kode = bacaBaris("Masukkan kode instansi: ");
        if (kode.empty()) {
            cout << "Kode instansi tidak boleh kosong." << endl;
            return false;
        }
        kodeInstansi = kode;
        peran = PERAN_INSTANSI;
        return true;
    }
    if (pil == 3) {
        for (int i = 0; i < 3; i++) {
            string user = bacaBaris("Username: ");
            string pass = bacaBaris("Password: ");
            if (user == ADMIN_USERNAME && pass == ADMIN_PASSWORD) {
                peran = PERAN_ADMIN;
                return true;
            }
            cout << "Username atau password salah. Sisa percobaan: " << 2 - i << endl;
        }
        return false;
    }
    cout << "Pilihan tidak valid." << endl;
    return false;
}

bool verifikasiPengaduan(ListChild &LC, string idPengaduan, string statusBaru) {
    adrChild C = findChild(LC, idPengaduan);
    if (C == NULL) return false;
    if (C->info.status != STATUS_MENUNGGU) return false;
    if (statusBaru != STATUS_TERVERIFIKASI && statusBaru != STATUS_DITOLAK) return false;
    C->info.status = statusBaru;
    return true;
}

void showPengaduanMenunggu(ListChild LC) {
    int n = 0;
    for (adrChild C = LC.first; C != NULL; C = C->next) {
        if (C->info.status == STATUS_MENUNGGU) {
            if (n == 0) cetakHeaderPengaduan(true);
            cetakBarisPengaduan(C, true);
            n++;
        }
    }
    if (n == 0) cout << "Tidak ada pengaduan yang menunggu verifikasi." << endl;
}

void isiDataAwal(ListParent &LP, ListChild &LC) {
    Instansi ins[5] = {
        {"I001", "Dinas Kependudukan dan Pencatatan Sipil", "Dinas", "Kota Bandung", 0},
        {"I002", "Badan Pertanahan Nasional", "Kantor Pertanahan", "Kota Bandung", 0},
        {"I003", "Kelurahan Sukamaju", "Kelurahan", "Kota Bandung", 0},
        {"I004", "Dinas Pekerjaan Umum", "Dinas", "Kota Semarang", 0},
        {"I005", "Dinas Pendidikan", "Dinas", "Kota Semarang", 0}
    };
    for (int i = 0; i < 5; i++) insertParent(LP, ins[i]);

    Pengaduan p[8] = {
        {"P001", "Sertifikat PTSL belum terbit", "Sertifikat program PTSL belum terbit lebih dari dua tahun.", "Pertanahan", "Budi", "01-12-2026", "", 4},
        {"P002", "KTP-el tak kunjung jadi", "Pembuatan KTP-el sudah tiga bulan tanpa kejelasan.", "Kependudukan", "Siti", "02-12-2026", "", 3},
        {"P003", "Jalan rusak berlubang", "Jalan utama kelurahan berlubang dan membahayakan pengendara.", "Fasilitas", "Andi", "02-12-2026", "", 5},
        {"P004", "Pungutan liar pengurusan dokumen", "Petugas meminta biaya di luar ketentuan saat mengurus dokumen.", "Korupsi", "Rina", "03-12-2026", "", 5},
        {"P005", "Antrean layanan sangat lama", "Antrean layanan memakan waktu lebih dari lima jam.", "Pelayanan", "Dewi", "03-12-2026", "", 2},
        {"P006", "Dugaan pungli parkir liar", "Parkir liar di pusat perbelanjaan dengan tarif tidak resmi.", "Korupsi", "Anonim", "04-12-2026", "", 3},
        {"P007", "Saluran air tersumbat", "Saluran air depan sekolah tersumbat dan menyebabkan banjir.", "Fasilitas", "Hadi", "04-12-2026", "", 4},
        {"P008", "Laporan tidak jelas", "Isi laporan tidak dapat dipahami.", "Lainnya", "Anonim", "05-12-2026", "", 1}
    };
    for (int i = 0; i < 8; i++) insertChild(LC, p[i]);

    verifikasiPengaduan(LC, "P001", STATUS_TERVERIFIKASI);
    verifikasiPengaduan(LC, "P002", STATUS_TERVERIFIKASI);
    verifikasiPengaduan(LC, "P003", STATUS_TERVERIFIKASI);
    verifikasiPengaduan(LC, "P004", STATUS_TERVERIFIKASI);
    verifikasiPengaduan(LC, "P005", STATUS_TERVERIFIKASI);
    verifikasiPengaduan(LC, "P007", STATUS_TERVERIFIKASI);
    verifikasiPengaduan(LC, "P008", STATUS_DITOLAK);

    insertRelasi(LP, LC, "I002", "P001");
    insertRelasi(LP, LC, "I003", "P001");
    insertRelasi(LP, LC, "I001", "P002");
    insertRelasi(LP, LC, "I004", "P003");
    insertRelasi(LP, LC, "I003", "P003");
    insertRelasi(LP, LC, "I001", "P004");
    insertRelasi(LP, LC, "I003", "P004");
    insertRelasi(LP, LC, "I001", "P005");
}

static void pesanRelasi(int hasil, const string &pesanBerhasil) {
    if (hasil == REL_BERHASIL) cout << pesanBerhasil << endl;
    else if (hasil == REL_INSTANSI_TIDAK_ADA) cout << "Gagal: instansi tidak ditemukan." << endl;
    else if (hasil == REL_PENGADUAN_TIDAK_ADA) cout << "Gagal: pengaduan tidak ditemukan." << endl;
    else if (hasil == REL_BELUM_TERVERIFIKASI) cout << "Gagal: pengaduan belum berstatus Terverifikasi." << endl;
    else if (hasil == REL_DUPLIKAT) cout << "Gagal: relasi antara instansi dan pengaduan itu sudah ada." << endl;
    else if (hasil == REL_RELASI_TIDAK_ADA) cout << "Gagal: relasi tidak ditemukan." << endl;
}

static void ajukanPengaduan(ListChild &LC) {
    judulMenu("AJUKAN PENGADUAN");
    Pengaduan x;
    x.judul = bacaBaris("Judul pengaduan: ");
    x.isiPengaduan = bacaBaris("Isi pengaduan: ");
    x.kategori = bacaBaris("Kategori (korupsi/fasilitas/kecurangan/dll: ");
    x.tanggal = bacaBaris("Tanggal (DD-MM-YYYY): ");
    x.urgensi = bacaInt("Tingkat urgensi (1-5): ");
    x.namaPelapor = bacaBaris("Nama pelapor (kosongkan jika anonim): ");
    if (x.namaPelapor.empty()) x.namaPelapor = "Anonim";

    if (x.judul.empty() || x.isiPengaduan.empty() || x.kategori.empty() || x.tanggal.empty() ||
        x.urgensi < URGENSI_MIN || x.urgensi > URGENSI_MAX) {
        cout << "\nData tidak lengkap atau urgensi tidak valid. Pengaduan tidak disimpan." << endl;
        tekanEnter();
        return;
    }

    x.idPengaduan = buatIdPengaduan(LC);
    insertChild(LC, x);
    cout << "\nPengaduan tersimpan dengan ID " << x.idPengaduan << "." << endl;
    cout << "Status: Menunggu verifikasi admin." << endl;
    tekanEnter();
}

static void lihatPublik(ListParent LP, ListChild LC) {
    judulMenu("PENGADUAN TERVERIFIKASI");
    int n = 0;
    for (adrChild C = LC.first; C != NULL; C = C->next) {
        if (C->info.status != STATUS_TERVERIFIKASI) continue;
        n++;
        cout << endl << n << ". [" << C->info.idPengaduan << "] " << C->info.judul << endl;
        cout << "   Kategori: " << C->info.kategori << " | Urgensi: " << C->info.urgensi
             << " | Tanggal: " << C->info.tanggal << endl;
        cout << "   Isi: " << C->info.isiPengaduan << endl;
        cout << "   Instansi terlapor:" << endl;
        if (cetakInstansiDariChild(LP, C, "     - ") == 0) {
            cout << "     (belum diteruskan ke instansi)" << endl;
        }
    }
    if (n == 0) cout << "Belum ada pengaduan terverifikasi." << endl;
    tekanEnter();
}

static void lihatStatistik(ListParent LP) {
    judulMenu("STATISTIK PENGADUAN PER INSTANSI");
    if (isEmptyParent(LP)) {
        cout << "Belum ada data instansi." << endl;
    } else {
        int total = countRelasiSetiapParent(LP);
        garis();
        cout << "Total relasi pengaduan-instansi: " << total << endl;
    }
    tekanEnter();
}

void menuWarga(ListParent &LP, ListChild &LC) {
    int pil;
    do {
        judulMenu("MENU WARGA");
        cout << " 1. Ajukan pengaduan" << endl;
        cout << " 2. Lihat pengaduan publik" << endl;
        cout << " 3. Statistik pengaduan per instansi" << endl;
        cout << " 0. Logout" << endl;
        pil = bacaInt("Pilih: ");
        if (pil == 1) ajukanPengaduan(LC);
        else if (pil == 2) lihatPublik(LP, LC);
        else if (pil == 3) lihatStatistik(LP);
        else if (pil != 0) cout << "Pilihan tidak valid." << endl;
    } while (pil != 0);
}

void menuInstansi(ListParent &LP, ListChild &LC, string kodeInstansi) {
    (void)LC;
    int pil;
    do {
        judulMenu("PENGADUAN UNTUK INSTANSI " + kodeInstansi);
        adrParent P = findParent(LP, kodeInstansi);
        if (P == NULL) {
            cout << "Data tidak tersedia: instansi dengan kode " << kodeInstansi << " tidak ditemukan." << endl;
        } else {
            cout << P->info.namaInstansi << endl << endl;
            int n = 0;
            for (adrRelasi R = P->firstRelasi; R != NULL; R = R->next) {
                if (R->child->info.status != STATUS_TERVERIFIKASI) continue;
                if (n == 0) cetakHeaderPengaduan(false);
                cetakBarisPengaduan(R->child, false);
                n++;
            }
            if (n == 0) cout << "Belum ada pengaduan untuk instansi ini." << endl;
            else cout << endl << "Jumlah pengaduan terverifikasi: " << n << endl;
        }

        cout << endl << " 1. Lihat lagi" << endl << " 0. Logout" << endl;
        do {
            pil = bacaInt("Pilih: ");
            if (pil != 0 && pil != 1) cout << "Pilihan tidak valid." << endl;
        } while (pil != 0 && pil != 1);
    } while (pil != 0);
}

static void adminInstansi(ListParent &LP) {
    int pil;
    do {
        judulMenu("KELOLA INSTANSI");
        cout << " 1. Tambah instansi" << endl;
        cout << " 2. Hapus instansi" << endl;
        cout << " 3. Cari instansi" << endl;
        cout << " 0. Kembali" << endl;
        pil = bacaInt("Pilih: ");

        if (pil == 1) {
            Instansi x;
            x.kodeInstansi = bacaBaris("Kode instansi: ");
            x.namaInstansi = bacaBaris("Nama instansi: ");
            x.jenisInstansi = bacaBaris("Jenis instansi: ");
            x.wilayah = bacaBaris("Wilayah: ");
            x.jumlahPengaduan = 0;
            if (x.kodeInstansi.empty() || x.namaInstansi.empty() || x.jenisInstansi.empty() || x.wilayah.empty()) {
                cout << "Semua data wajib diisi." << endl;
            } else if (insertParent(LP, x)) {
                cout << "Instansi berhasil ditambahkan." << endl;
            } else {
                cout << "Gagal: kode instansi sudah dipakai." << endl;
            }
            tekanEnter();
        } else if (pil == 2) {
            string kode = bacaBaris("Kode instansi yang dihapus: ");
            if (deleteParent(LP, kode)) cout << "Instansi beserta seluruh relasinya dihapus." << endl;
            else cout << "Instansi tidak ditemukan." << endl;
            tekanEnter();
        } else if (pil == 3) {
            cout << " 1. Cari berdasarkan kode" << endl;
            cout << " 2. Cari berdasarkan nama" << endl;
            int m = bacaInt("Pilih: ");
            adrParent P = NULL;
            if (m == 1) P = findParent(LP, bacaBaris("Kode instansi: "));
            else if (m == 2) P = findParentByNama(LP, bacaBaris("Nama instansi: "));
            else cout << "Pilihan tidak valid." << endl;
            if (m == 1 || m == 2) {
                cout << endl;
                if (P == NULL) cout << "Instansi tidak ditemukan." << endl;
                else cetakDetailInstansi(P);
            }
            tekanEnter();
        } else if (pil != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pil != 0);
}

static void adminPengaduan(ListParent &LP, ListChild &LC) {
    int pil;
    do {
        judulMenu("KELOLA PENGADUAN");
        cout << " 1. Tambah pengaduan" << endl;
        cout << " 2. Hapus pengaduan" << endl;
        cout << " 3. Cari pengaduan" << endl;
        cout << " 0. Kembali" << endl;
        pil = bacaInt("Pilih: ");

        if (pil == 1) {
            Pengaduan x;
            x.idPengaduan = bacaBaris("ID pengaduan: ");
            x.judul = bacaBaris("Judul: ");
            x.isiPengaduan = bacaBaris("Isi: ");
            x.kategori = bacaBaris("Kategori: ");
            x.tanggal = bacaBaris("Tanggal: ");
            x.namaPelapor = bacaBaris("Nama pelapor: ");
            x.urgensi = bacaInt("Urgensi (1-5)   : ");
            if (x.idPengaduan.empty() || x.judul.empty() || x.isiPengaduan.empty() || x.kategori.empty() ||
                x.tanggal.empty() || x.namaPelapor.empty() || x.urgensi < URGENSI_MIN || x.urgensi > URGENSI_MAX) {
                cout << "Data tidak lengkap atau urgensi tidak valid." << endl;
            } else if (insertChild(LC, x)) {
                cout << "Pengaduan ditambahkan dengan status Menunggu." << endl;
            } else {
                cout << "Gagal: ID pengaduan sudah dipakai." << endl;
            }
            tekanEnter();
        } else if (pil == 2) {
            string id = bacaBaris("ID pengaduan yang dihapus: ");
            if (deleteChild(LP, LC, id)) cout << "Pengaduan beserta semua relasinya dihapus." << endl;
            else cout << "Pengaduan tidak ditemukan." << endl;
            tekanEnter();
        } else if (pil == 3) {
            cout << " 1. Cari berdasarkan ID" << endl;
            cout << " 2. Cari berdasarkan judul" << endl;
            int m = bacaInt("Pilih: ");
            adrChild C = NULL;
            if (m == 1) C = findChild(LC, bacaBaris("ID pengaduan: "));
            else if (m == 2) C = findChildByJudul(LC, bacaBaris("Judul pengaduan: "));
            else cout << "Pilihan tidak valid." << endl;
            if (m == 1 || m == 2) {
                cout << endl;
                if (C == NULL) cout << "Pengaduan tidak ditemukan." << endl;
                else cetakDetailPengaduan(C);
            }
            tekanEnter();
        } else if (pil != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pil != 0);
}

static void adminRelasi(ListParent &LP, ListChild &LC) {
    int pil;
    do {
        judulMenu("KELOLA JUMLAH LAPORAN");
        cout << " 1. Tambah jumlah laporan" << endl;
        cout << " 2. Hapus jumlah laporan" << endl;
        cout << " 3. Cari jumlah laporan" << endl;
        cout << " 4. Edit jumlah laporan" << endl;
        cout << " 0. Kembali" << endl;
        pil = bacaInt("Pilih: ");

        if (pil == 1) {
            string kode = bacaBaris("Kode instansi: ");
            string id = bacaBaris("ID pengaduan: ");
            pesanRelasi(insertRelasi(LP, LC, kode, id), "Jumlah Laporan berhasil dibuat.");
            tekanEnter();
        } else if (pil == 2) {
            string kode = bacaBaris("Kode instansi: ");
            string id = bacaBaris("ID pengaduan: ");
            pesanRelasi(deleteRelasi(LP, kode, id), "Jumlah Laporan berhasil dihapus.");
            tekanEnter();
        } else if (pil == 3) {
            string kode = bacaBaris("Kode instansi: ");
            string id = bacaBaris("ID pengaduan: ");
            adrParent P = findParent(LP, kode);
            adrChild C = findChild(LC, id);
            if (P == NULL) cout << "Instansi tidak ditemukan." << endl;
            else if (C == NULL) cout << "Pengaduan tidak ditemukan." << endl;
            else if (isRelasiAda(LP, kode, id)) {
                cout << "Relasi ditemukan: " << P->info.namaInstansi << " berelasi dengan pengaduan ["
                     << C->info.idPengaduan << "] " << C->info.judul << "." << endl;
            } else {
                cout << "Instansi dan pengaduan tersebut tidak memiliki laporan apapun." << endl;
            }
            tekanEnter();
        } else if (pil == 4) {
            string kode = bacaBaris("Kode instansi: ");
            showChildDariParent(LP, kode);
            string lama = bacaBaris("ID pengaduan lama: ");
            string baru = bacaBaris("ID pengaduan pengganti: ");
            pesanRelasi(editRelasi(LP, LC, kode, lama, baru), "Jumlah laporan berhasil diubah.");
            tekanEnter();
        } else if (pil != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pil != 0);
}

static void adminTampil(ListParent &LP, ListChild &LC) {
    int pil;
    do {
        judulMenu("TAMPILKAN DATA");
        cout << " 1. Semua instansi" << endl;
        cout << " 2. Semua pengaduan" << endl;
        cout << " 3. Pengaduan dari instansi tertentu" << endl;
        cout << " 4. Setiap instansi beserta pengaduannya" << endl;
        cout << " 5. Setiap pengaduan beserta instansinya" << endl;
        cout << " 6. Instansi yang berelasi dengan pengaduan tertentu" << endl;
        cout << " 0. Kembali" << endl;
        pil = bacaInt("Pilih: ");

        if (pil == 1) {
            cout << endl;
            showAllParent(LP);
            tekanEnter();
        } else if (pil == 2) {
            cout << endl;
            showAllChild(LC, false);
            tekanEnter();
        } else if (pil == 3) {
            string kode = bacaBaris("Kode instansi: ");
            cout << endl;
            showChildDariParent(LP, kode);
            tekanEnter();
        } else if (pil == 4) {
            showParentBesertaChild(LP);
            tekanEnter();
        } else if (pil == 5) {
            showChildBesertaParent(LP, LC);
            tekanEnter();
        } else if (pil == 6) {
            string id = bacaBaris("ID pengaduan: ");
            cout << endl;
            showParentDariChild(LP, id);
            tekanEnter();
        } else if (pil != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pil != 0);
}

static void adminStatistik(ListParent &LP, ListChild &LC) {
    int pil;
    do {
        judulMenu("STATISTIK");
        cout << " 1. Jumlah pengaduan pada setiap instansi" << endl;
        cout << " 2. Jumlah instansi dari pengaduan tertentu" << endl;
        cout << " 3. Pengaduan yang belum memiliki relasi" << endl;
        cout << " 0. Kembali" << endl;
        pil = bacaInt("Pilih: ");

        if (pil == 1) {
            cout << endl;
            int total = countRelasiSetiapParent(LP);
            garis();
            cout << "Total relasi: " << total << endl;
            tekanEnter();
        } else if (pil == 2) {
            string id = bacaBaris("ID pengaduan: ");
            adrChild C = findChild(LC, id);
            cout << endl;
            if (C == NULL) {
                cout << "Pengaduan tidak ditemukan." << endl;
            } else {
                cout << "Pengaduan [" << C->info.idPengaduan << "] " << C->info.judul << endl;
                cout << "Jumlah instansi terkait: " << countRelasiChild(LP, C) << endl;
            }
            tekanEnter();
        } else if (pil == 3) {
            cout << endl;
            cout << "Jumlah pengaduan tanpa relasi: " << countChildTanpaRelasi(LP, LC) << endl << endl;
            showChildTanpaRelasi(LP, LC);
            tekanEnter();
        } else if (pil != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pil != 0);
}

static void adminVerifikasi(ListParent &LP, ListChild &LC) {
    judulMenu("VERIFIKASI PENGADUAN");
    showPengaduanMenunggu(LC);
    if (hitungMenunggu(LC) == 0) {
        tekanEnter();
        return;
    }

    string id = bacaBaris("\nID pengaduan yang direview (kosongkan untuk batal): ");
    if (id.empty()) return;

    adrChild C = findChild(LC, id);
    if (C == NULL) {
        cout << "Pengaduan tidak ditemukan." << endl;
        tekanEnter();
        return;
    }
    if (C->info.status != STATUS_MENUNGGU) {
        cout << "Pengaduan ini sudah berstatus " << C->info.status << "." << endl;
        tekanEnter();
        return;
    }

    cout << endl;
    cetakDetailPengaduan(C);
    cout << endl << " 1. Verifikasi (tampil di publik)" << endl;
    cout << " 2. Tolak" << endl;
    cout << " 0. Batal" << endl;
    int pil = bacaInt("Pilih: ");

    if (pil == 1) {
        verifikasiPengaduan(LC, id, STATUS_TERVERIFIKASI);
        cout << "Pengaduan berstatus Terverifikasi." << endl;
        cout << "Hubungkan ke instansi terlapor (kosongkan kode untuk selesai)." << endl;
        while (true) {
            string kode = bacaBaris("Kode instansi: ");
            if (kode.empty()) break;
            pesanRelasi(insertRelasi(LP, LC, kode, id), "Relasi berhasil dibuat.");
        }
    } else if (pil == 2) {
        verifikasiPengaduan(LC, id, STATUS_DITOLAK);
        cout << "Pengaduan berstatus Ditolak." << endl;
    } else {
        cout << "Dibatalkan." << endl;
    }
    tekanEnter();
}

void menuAdmin(ListParent &LP, ListChild &LC) {
    int pil;
    do {
        judulMenu("MENU ADMIN");
        cout << " 1. Kelola instansi" << endl;
        cout << " 2. Kelola pengaduan" << endl;
        cout << " 3. Kelola jumlah laporan" << endl;
        cout << " 4. Tampilkan data" << endl;
        cout << " 5. Statistik" << endl;
        cout << " 6. Verifikasi pengaduan" << endl;
        cout << " 0. Logout" << endl;
        pil = bacaInt("Pilih: ");

        if (pil == 1) adminInstansi(LP);
        else if (pil == 2) adminPengaduan(LP, LC);
        else if (pil == 3) adminRelasi(LP, LC);
        else if (pil == 4) adminTampil(LP, LC);
        else if (pil == 5) adminStatistik(LP, LC);
        else if (pil == 6) adminVerifikasi(LP, LC);
        else if (pil != 0) cout << "Pilihan tidak valid." << endl;
    } while (pil != 0);
}
