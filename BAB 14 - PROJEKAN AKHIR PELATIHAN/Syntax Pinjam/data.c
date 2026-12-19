#include "pinjam.h"
#include <ctype.h>
#include <string.h>

int cariAkun(const Akun akun[], int jumlah, const char *pengguna)
{
    for (int i = 0; i < jumlah; i++) {
        if (strcmp(akun[i].pengguna, pengguna) == 0)
            return i;
    }
    return -1;
}

int kodeBarangValid(char kode[])
{
    if (strlen(kode) != 4)
        return 0;
    kode[0] = toupper((unsigned char)kode[0]);
    if (kode[0] != 'K')
        return 0;
    for (int i = 1; i < 4; i++) {
        if (!isdigit((unsigned char)kode[i]))
            return 0;
    }
    return 1;
}

int cariKodeBarang(const Barang barang[], int jumlah, const char *kode)
{
    for (int i = 0; i < jumlah; i++) {
        if (strcmp(barang[i].kode, kode) == 0)
            return i;
    }
    return -1;
}

int namaBarangCocok(const char *nama, const char *kata)
{
    for (int i = 0; nama[i] != '\0'; i++) {
        int j = 0;
        while (nama[i + j] != '\0' && kata[j] != '\0' &&
               tolower((unsigned char)nama[i + j]) == tolower((unsigned char)kata[j])) {
            j++;
        }
        if (kata[j] == '\0')
            return 1;
    }
    return 0;
}

int cariNamaBarang(const Barang barang[], int jumlah, const char *nama)
{
    // Panjang harus sama agar "Tripod 2" tidak dianggap sama dengan "Tripod".
    for (int i = 0; i < jumlah; i++) {
        if (strlen(barang[i].nama) == strlen(nama) && namaBarangCocok(barang[i].nama, nama))
            return i;
    }
    return -1;
}

void urutkanBarang(Barang daftar[], int jumlah)
{
    // Insertion sort pada salinan katalog.
    for (int i = 1; i < jumlah; i++) {
        Barang kunci = daftar[i];
        int j = i - 1;
        while (j >= 0 && strcmp(daftar[j].nama, kunci.nama) > 0) {
            daftar[j + 1] = daftar[j];
            j--;
        }
        daftar[j + 1] = kunci;
    }
}

int cariIdPinjam(const Data *data, int id)
{
    for (int i = 0; i < data->jumlahPinjaman; i++) {
        if (data->pinjaman[i].id == id)
            return i;
    }
    return -1;
}

// Username kosong menghitung seluruh unit alat yang sedang dipinjam.
int jumlahDipinjam(const Data *data, const char *kode, const char *pengguna)
{
    int jumlah = 0;
    for (int i = 0; i < data->jumlahPinjaman; i++) {
        const Pinjaman *p = &data->pinjaman[i];
        if (strcmp(p->kode, kode) == 0 &&
            (pengguna[0] == '\0' || strcmp(p->pengguna, pengguna) == 0))
            jumlah++;
    }
    return jumlah;
}
