#include "validasi.h"

typedef struct {
    int id;
    char nama[61];
    char jabatan[41];
    char divisi[41];
} Pengurus;

typedef struct Penugasan {
    int idPengurus;
    char tugas[61];
    struct Penugasan *next;
} Penugasan;

typedef struct {
    int id;
    char nama[61];
    char tanggal[11];
    int kuota;
    Penugasan *petugas;
    Penugasan *front;
    Penugasan *rear;
} Kegiatan;

typedef struct {
    char nama[21];
    char sandi[20];
    char peran;
} Akun;

typedef struct {
    Akun akun[100];
    int jumlahAkun;
    Pengurus pengurus[100];
    int jumlahPengurus;
    Kegiatan kegiatan[100];
    int jumlahKegiatan;
} Data;

typedef struct {
    const Pengurus *pengurus;
    const char *tugas;
} BarisRekap;

const Akun *cariAkun(const Data *data, const char *nama);

const Pengurus *cariPengurus(const Data *data, int id);
Kegiatan *cariKegiatan(Data *data, int id);
Penugasan *cariPenugasan(const Kegiatan *kegiatan, int idPengurus);
int hitungPetugas(const Kegiatan *kegiatan);
int tambahPenugasan(Kegiatan *kegiatan, int idPengurus, const char *tugas, int menunggu);
int lepasPenugasan(Kegiatan *kegiatan, int idPengurus);
void urutkanRekap(BarisRekap baris[], int jumlah, int menurutDivisi);

int muatData(Data *data);
int simpanAkunBaru(const Akun *akun);
int simpanKegiatanBaru(const Kegiatan *kegiatan);
int simpanPenugasanBaru(const Kegiatan *kegiatan, const Penugasan *node, int menunggu);
int simpanKegiatan(const Data *data);
int simpanSemuaPenugasan(const Data *data);
void bebaskanData(Data *data);
