#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

const string STATUS_MENUNGGU = "Menunggu";
const string STATUS_TERVERIFIKASI = "Terverifikasi";
const string STATUS_DITOLAK = "Ditolak";

const int URGENSI_MIN = 1;
const int URGENSI_MAX = 5;

const int PERAN_WARGA = 1;
const int PERAN_INSTANSI = 2;
const int PERAN_ADMIN = 3;

const int REL_BERHASIL = 0;
const int REL_INSTANSI_TIDAK_ADA = 1;
const int REL_PENGADUAN_TIDAK_ADA = 2;
const int REL_BELUM_TERVERIFIKASI = 3;
const int REL_DUPLIKAT = 4;
const int REL_RELASI_TIDAK_ADA = 5;

typedef struct elmParent *adrParent;
typedef struct elmChild *adrChild;
typedef struct elmRelasi *adrRelasi;

struct Instansi {
    string kodeInstansi;
    string namaInstansi;
    string jenisInstansi;
    string wilayah;
    int jumlahPengaduan;
};

struct Pengaduan {
    string idPengaduan;
    string judul;
    string isiPengaduan;
    string kategori;
    string namaPelapor;
    string tanggal;
    string status;
    int urgensi;
};

struct elmRelasi {
    adrChild child;
    adrRelasi next;
};

struct elmChild {
    Pengaduan info;
    adrChild next;
};

struct elmParent {
    Instansi info;
    adrRelasi firstRelasi;
    adrParent next;
};

struct ListParent {
    adrParent first;
};

struct ListChild {
    adrChild first;
};

void createListParent(ListParent &LP);
void createListChild(ListChild &LC);
bool isEmptyParent(ListParent LP);
bool isEmptyChild(ListChild LC);
adrParent alokasiParent(Instansi x);
adrChild alokasiChild(Pengaduan x);
adrRelasi alokasiRelasi(adrChild C);
void dealokasiParent(adrParent &P);
void dealokasiChild(adrChild &C);
void dealokasiRelasi(adrRelasi &R);

bool insertParent(ListParent &LP, Instansi x);
bool insertChild(ListChild &LC, Pengaduan x);
int insertRelasi(ListParent &LP, ListChild LC, string kodeInstansi, string idPengaduan);

bool deleteParent(ListParent &LP, string kodeInstansi);
bool deleteChild(ListParent &LP, ListChild &LC, string idPengaduan);
int deleteRelasi(ListParent &LP, string kodeInstansi, string idPengaduan);

adrParent findParent(ListParent LP, string kodeInstansi);
adrParent findParentByNama(ListParent LP, string namaInstansi);
adrChild findChild(ListChild LC, string idPengaduan);
adrChild findChildByJudul(ListChild LC, string judul);
adrRelasi findRelasi(adrParent P, adrChild C);
bool isRelasiAda(ListParent LP, string kodeInstansi, string idPengaduan);

void showAllParent(ListParent LP);
void showAllChild(ListChild LC, bool tampilanPublik);
void showChildDariParent(ListParent LP, string kodeInstansi);
void showParentBesertaChild(ListParent LP);
void showChildBesertaParent(ListParent LP, ListChild LC);
void showParentDariChild(ListParent LP, string idPengaduan);

int countRelasiParent(adrParent P);
int countRelasiSetiapParent(ListParent LP);
int countRelasiChild(ListParent LP, adrChild C);
bool isChildBerelasi(ListParent LP, adrChild C);
int countChildTanpaRelasi(ListParent LP, ListChild LC);
void showChildTanpaRelasi(ListParent LP, ListChild LC);

int editRelasi(ListParent &LP, ListChild LC, string kodeInstansi, string idPengaduanLama, string idPengaduanBaru);

bool loginSimulasi(int &peran, string &kodeInstansi);
bool verifikasiPengaduan(ListChild &LC, string idPengaduan, string statusBaru);
void showPengaduanMenunggu(ListChild LC);
void isiDataAwal(ListParent &LP, ListChild &LC);

void menuAdmin(ListParent &LP, ListChild &LC);
void menuWarga(ListParent &LP, ListChild &LC);
void menuInstansi(ListParent &LP, ListChild &LC, string kodeInstansi);

#endif
