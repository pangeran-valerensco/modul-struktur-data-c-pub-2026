#include "syntax.h"
#include <stdio.h>
#include <string.h>

int muatAkun(Data *data, char baris[])
{
    char *kolom[3];
    if (!pisahkanKolom(baris, kolom, 3) || data->jumlahAkun >= 100 ||
        !teksValid(kolom[0], 21) || !sandiValid(kolom[1]) || cariAkun(data, kolom[0]) ||
        (strcmp(kolom[2], "A") != 0 && strcmp(kolom[2], "U") != 0))
        return 0;

    for (int i = 0; kolom[0][i]; i++) {
        if (!karakterNamaAkun((unsigned char)kolom[0][i]))
            return 0;
    }

    Akun *baru = &data->akun[data->jumlahAkun++];
    strcpy(baru->nama, kolom[0]);
    strcpy(baru->sandi, kolom[1]);
    baru->peran = kolom[2][0];
    return 1;
}

int muatPengurus(Data *data, char baris[])
{
    char *kolom[4];
    int id;
    if (!pisahkanKolom(baris, kolom, 4) || !bacaBilangan(kolom[0], &id) || id == 0 ||
        data->jumlahPengurus >= (int)(sizeof data->pengurus / sizeof data->pengurus[0]) || cariPengurus(data, id) ||
        !teksValid(kolom[1], sizeof data->pengurus[0].nama) ||
        !teksValid(kolom[2], sizeof data->pengurus[0].jabatan) ||
        !teksValid(kolom[3], sizeof data->pengurus[0].divisi))
        return 0;

    Pengurus *baru = &data->pengurus[data->jumlahPengurus++];
    baru->id = id;
    strcpy(baru->nama, kolom[1]);
    strcpy(baru->jabatan, kolom[2]);
    strcpy(baru->divisi, kolom[3]);
    return 1;
}

// Format lama menyimpan tiga kolom.
int adaKolomKeempat(const char *baris)
{
    int jumlahPemisah = 0;
    for (int i = 0; baris[i]; i++) {
        if (baris[i] == '/')
            jumlahPemisah++;
    }
    if (jumlahPemisah >= 3)
        return 1;
    return 0;
}

int muatKegiatan(Data *data, char baris[])
{
    char *kolom[4];
    int id, kuota = 100;
    int jumlahKolom = 3;
    if (adaKolomKeempat(baris))
        jumlahKolom = 4;

    if (!pisahkanKolom(baris, kolom, jumlahKolom))
        return 0;
    if (jumlahKolom == 4) {
        if (!bacaBilangan(kolom[3], &kuota) || kuota < 1 || kuota > 100)
            return 0;
    }
    if (!bacaBilangan(kolom[0], &id) || id == 0 ||
        data->jumlahKegiatan >= (int)(sizeof data->kegiatan / sizeof data->kegiatan[0]) || cariKegiatan(data, id) ||
        !teksValid(kolom[1], sizeof data->kegiatan[0].nama) || !tanggalValid(kolom[2]))
        return 0;

    Kegiatan *baru = &data->kegiatan[data->jumlahKegiatan++];
    baru->id = id;
    strcpy(baru->nama, kolom[1]);
    strcpy(baru->tanggal, kolom[2]);
    baru->kuota = kuota;
    baru->petugas = NULL;
    baru->front = NULL;
    baru->rear = NULL;
    return 1;
}

int muatPenugasan(Data *data, char baris[])
{
    char *kolom[4];
    int idKegiatan, idPengurus;
    int jumlahKolom = 3, menunggu = 0;
    if (adaKolomKeempat(baris))
        jumlahKolom = 4;
    if (!pisahkanKolom(baris, kolom, jumlahKolom))
        return 0;
    if (jumlahKolom == 4) {
        if (strcmp(kolom[3], "T") == 0)
            menunggu = 1;
        else if (strcmp(kolom[3], "P") != 0)
            return 0;
    }
    if (!bacaBilangan(kolom[0], &idKegiatan) ||
        !bacaBilangan(kolom[1], &idPengurus) || !teksValid(kolom[2], 61))
        return 0;

    Kegiatan *kegiatan = cariKegiatan(data, idKegiatan);
    if (!kegiatan || !cariPengurus(data, idPengurus) || cariPenugasan(kegiatan, idPengurus))
        return 0;
    if (!menunggu && hitungPetugas(kegiatan) >= kegiatan->kuota)
        return 0;
    return tambahPenugasan(kegiatan, idPengurus, kolom[2], menunggu);
}

int muatFile(Data *data, const char *namaFile)
{
    FILE *file = fopen(namaFile, "r");
    if (!file) {
        printf("File %s tidak bisa dibuka.\n", namaFile);
        return 0;
    }

    int fileAkun = strcmp(namaFile, "data/akun.txt") == 0;
    int filePengurus = strcmp(namaFile, "data/pengurus.txt") == 0;
    int fileKegiatan = strcmp(namaFile, "data/kegiatan.txt") == 0;
    char baris[256];
    int nomor = 0;
    int valid = 1;
    while (fgets(baris, sizeof baris, file)) {
        nomor++;
        if (strlen(baris) == sizeof baris - 1 && strchr(baris, '\n') == NULL) {
            valid = 0;
            break;
        }
        pangkasSpasi(baris);
        if (!*baris)
            continue;
        if (fileAkun)
            valid = muatAkun(data, baris);
        else if (filePengurus)
            valid = muatPengurus(data, baris);
        else if (fileKegiatan)
            valid = muatKegiatan(data, baris);
        else
            valid = muatPenugasan(data, baris);
        if (!valid)
            break;
    }
    if (!valid)
        printf("Data tidak dapat dimuat dari %s, baris %d.\n", namaFile, nomor);
    if (ferror(file)) {
        printf("Gagal membaca %s.\n", namaFile);
        valid = 0;
    }
    if (fclose(file) == EOF)
        valid = 0;
    return valid;
}

int muatData(Data *data)
{
    if (muatFile(data, "data/akun.txt") == 0)
        return 0;
    if (muatFile(data, "data/pengurus.txt") == 0)
        return 0;
    if (muatFile(data, "data/kegiatan.txt") == 0)
        return 0;
    if (muatFile(data, "data/penugasan.txt") == 0)
        return 0;

    for (int i = 0; i < data->jumlahKegiatan; i++) {
        Kegiatan *kegiatan = &data->kegiatan[i];
        if (kegiatan->front && hitungPetugas(kegiatan) < kegiatan->kuota) {
            printf("Daftar tunggu kegiatan %d ada saat kuota masih tersedia.\n", kegiatan->id);
            return 0;
        }
    }
    return 1;
}

int fileSudahAda(const char *nama)
{
    FILE *file = fopen(nama, "r");
    if (file == NULL)
        return 0;

    fclose(file);
    return 1;
}

int pasangFile(FILE *file, int berhasil, const char *sementara,
               const char *tujuan, const char *cadangan)
{
    if (fclose(file) == EOF)
        berhasil = 0;
    if (!berhasil || fileSudahAda(cadangan) || rename(tujuan, cadangan) != 0) {
        remove(sementara);
        return 0;
    }

    // Jika pemasangan gagal, coba kembalikan file yang sebelumnya aktif.
    if (rename(sementara, tujuan) != 0) {
        if (rename(cadangan, tujuan) != 0)
            printf("Pulihkan data dari %s sebelum menjalankan ulang.\n", cadangan);
        remove(sementara);
        return 0;
    }

    if (remove(cadangan) != 0)
        printf("Data tersimpan. Cadangan lama masih ada di %s.\n", cadangan);
    return 1;
}

FILE *bukaUntukTambah(const char *nama)
{
    FILE *file = fopen(nama, "r");
    if (!file)
        return NULL;

    char baris[256], terakhir = '\n';
    while (fgets(baris, sizeof baris, file) != NULL) {
        int panjang = strlen(baris);
        if (panjang > 0)
            terakhir = baris[panjang - 1];
    }
    int gagal = ferror(file);
    if (fclose(file) == EOF)
        return NULL;
    if (gagal)
        return NULL;

    file = fopen(nama, "a");
    if (file != NULL && terakhir != '\n') {
        if (fprintf(file, "\n") < 0) {
            fclose(file);
            return NULL;
        }
    }
    return file;
}

int tulisKegiatan(FILE *file, const Kegiatan *kegiatan)
{
    int jumlah = fprintf(file, "%d/%s/%s/%d\n", kegiatan->id, kegiatan->nama,
                         kegiatan->tanggal, kegiatan->kuota);
    if (jumlah < 0)
        return 0;
    return 1;
}

int tulisPenugasan(FILE *file, const Kegiatan *kegiatan, const Penugasan *node, char status)
{
    int jumlah = fprintf(file, "%d/%d/%s/%c\n", kegiatan->id, node->idPengurus,
                         node->tugas, status);
    if (jumlah < 0)
        return 0;
    return 1;
}

int simpanAkunBaru(const Akun *akun)
{
    FILE *file = bukaUntukTambah("data/akun.txt");
    if (!file)
        return 0;
    int jumlah = fprintf(file, "%s/%s/%c\n", akun->nama, akun->sandi, akun->peran);
    int hasilTutup = fclose(file);
    if (jumlah < 0 || hasilTutup == EOF)
        return 0;
    return 1;
}

int simpanKegiatanBaru(const Kegiatan *kegiatan)
{
    FILE *file = bukaUntukTambah("data/kegiatan.txt");
    if (!file)
        return 0;
    int tertulis = tulisKegiatan(file, kegiatan);
    if (fclose(file) == EOF)
        return 0;
    return tertulis;
}

int simpanPenugasanBaru(const Kegiatan *kegiatan, const Penugasan *node, int menunggu)
{
    FILE *file = bukaUntukTambah("data/penugasan.txt");
    if (!file)
        return 0;
    char status = 'P';
    if (menunggu == 1)
        status = 'T';
    int tertulis = tulisPenugasan(file, kegiatan, node, status);
    if (fclose(file) == EOF)
        return 0;
    return tertulis;
}

int simpanKegiatan(const Data *data)
{
    const char *sementara = "data/kegiatan.tmp";
    if (fileSudahAda(sementara))
        return 0;
    FILE *file = fopen(sementara, "w");
    if (!file)
        return 0;

    int berhasil = 1;
    for (int i = 0; i < data->jumlahKegiatan && berhasil; i++) {
        const Kegiatan *k = &data->kegiatan[i];
        berhasil = tulisKegiatan(file, k);
    }
    return pasangFile(file, berhasil, sementara, "data/kegiatan.txt", "data/kegiatan.bak");
}

int simpanSemuaPenugasan(const Data *data)
{
    const char *sementara = "data/penugasan.tmp";
    if (fileSudahAda(sementara))
        return 0;
    FILE *file = fopen(sementara, "w");
    if (!file)
        return 0;

    int berhasil = 1;
    for (int i = 0; i < data->jumlahKegiatan && berhasil; i++) {
        const Kegiatan *k = &data->kegiatan[i];
        for (const Penugasan *node = k->petugas; node && berhasil; node = node->next)
            berhasil = tulisPenugasan(file, k, node, 'P');
        for (const Penugasan *node = k->front; node && berhasil; node = node->next)
            berhasil = tulisPenugasan(file, k, node, 'T');
    }
    return pasangFile(file, berhasil, sementara, "data/penugasan.txt", "data/penugasan.bak");
}
