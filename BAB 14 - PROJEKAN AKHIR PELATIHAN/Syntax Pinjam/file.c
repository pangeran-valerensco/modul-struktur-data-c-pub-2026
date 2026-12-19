#include "pinjam.h"
#include "validasi.h"
#include <stdio.h>
#include <string.h>

// ========== MEMBACA DATA AKUN ==========
int muatAkun(Data *data)
{
    FILE *file = fopen("data/akun.txt", "r");
    if (file == NULL) {
        printf("File data/akun.txt tidak dapat dibuka.\n");
        return 0;
    }

    Akun akun;
    char akhir;
    int hasil;
    data->jumlahAkun = 0;

    // Baca empat kolom dan satu karakter akhir baris.
    while (1) {
        hasil = fscanf(file, "%20[^/\r\n]/%50[^/\r\n]/%19[^/\r\n]/%c%c",
                       akun.pengguna, akun.nama, akun.sandi, &akun.peran, &akhir);
        if (hasil == EOF)
            break;
        if (hasil != 5 || akhir != '\n' || data->jumlahAkun >= 100)
            break;
        if (akun.peran != 'A' && akun.peran != 'U')
            break;
        if (!teksValid(akun.nama, 51) || !sandiValid(akun.sandi))
            break;

        int i = 0;
        while (akun.pengguna[i] != '\0' && karakterNamaAkun((unsigned char)akun.pengguna[i]))
            i++;
        if (akun.pengguna[i] != '\0' || cariAkun(data->akun, data->jumlahAkun, akun.pengguna) != -1)
            break;

        data->akun[data->jumlahAkun] = akun;
        data->jumlahAkun++;
    }

    int gagalBaca = ferror(file);
    int hasilTutup = fclose(file);
    if (gagalBaca || hasilTutup == EOF) {
        printf("Gagal membaca atau menutup data/akun.txt.\n");
        return 0;
    }
    if (hasil != EOF) {
        printf("Periksa data/akun.txt baris %d. Gunakan empat kolom dan akhiri dengan Enter.\n",
               data->jumlahAkun + 1);
        return 0;
    }
    return 1;
}

// ========== MEMBACA DATA ALAT ==========
int muatBarang(Data *data)
{
    FILE *file = fopen("data/inventaris.txt", "r");
    if (file == NULL) {
        printf("File data/inventaris.txt tidak dapat dibuka.\n");
        return 0;
    }

    Barang barang;
    char jumlah[11], akhir;
    int hasil;
    data->jumlahBarang = 0;

    while (1) {
        // Baca jumlah sebagai teks agar nilai seperti 6abc ditolak seluruhnya.
        hasil = fscanf(file, "%4[^/\r\n]/%50[^/\r\n]/%24[^/\r\n]/%10[^/\r\n]%c",
                       barang.kode, barang.nama, barang.kategori, jumlah, &akhir);
        if (hasil == EOF)
            break;
        if (hasil != 5 || akhir != '\n' || data->jumlahBarang >= 100)
            break;
        if (!kodeBarangValid(barang.kode) ||
            cariKodeBarang(data->barang, data->jumlahBarang, barang.kode) != -1)
            break;
        if (!teksValid(barang.nama, 51) || !teksValid(barang.kategori, 25))
            break;
        if (cariNamaBarang(data->barang, data->jumlahBarang, barang.nama) != -1)
            break;
        if (!bacaBilangan(jumlah, &barang.total) || barang.total < 1 || barang.total > 999)
            break;

        data->barang[data->jumlahBarang] = barang;
        data->jumlahBarang++;
    }

    int gagalBaca = ferror(file);
    int hasilTutup = fclose(file);
    if (gagalBaca || hasilTutup == EOF) {
        printf("Gagal membaca atau menutup data/inventaris.txt.\n");
        return 0;
    }
    if (hasil != EOF) {
        printf("Periksa data/inventaris.txt baris %d. Gunakan kode K dan tiga digit, nama unik, kategori dan jumlah 1-999.\n",
               data->jumlahBarang + 1);
        return 0;
    }
    return 1;
}

int muatPinjaman(Data *data)
{
    FILE *file = fopen("data/peminjaman.txt", "r");
    if (file == NULL) {
        printf("File data/peminjaman.txt tidak dapat dibuka.\n");
        return 0;
    }
    int berhasil = 1;
    while (1) {
        Pinjaman p;
        char id[4], akhir;
        int hasil = fscanf(file, "%3[0-9]/%20[^/\r\n]/%4[^/\r\n]%c", id, p.pengguna, p.kode, &akhir);
        if (hasil == EOF)
            break;
        if (hasil != 4 || akhir != '\n' || strlen(id) != 3 ||
            !bacaBilangan(id, &p.id) || p.id < 1 || p.id > 100 ||
            cariIdPinjam(data, p.id) != -1) {
            berhasil = 0;
            break;
        }
        int akun = cariAkun(data->akun, data->jumlahAkun, p.pengguna);
        int alat = cariKodeBarang(data->barang, data->jumlahBarang, p.kode);
        if (akun == -1 || data->akun[akun].peran != 'U' || alat == -1 ||
            jumlahDipinjam(data, p.kode, p.pengguna) != 0 ||
            jumlahDipinjam(data, p.kode, "") >= data->barang[alat].total) {
            berhasil = 0;
            break;
        }
        data->pinjaman[data->jumlahPinjaman++] = p;
    }
    if (ferror(file))
        berhasil = 0;
    if (fclose(file) == EOF)
        berhasil = 0;
    if (!berhasil)
        printf("Periksa data/peminjaman.txt baris %d.\n", data->jumlahPinjaman + 1);
    return berhasil;
}

int muatAntrean(Data *data)
{
    FILE *file = fopen("data/antrean.txt", "r");
    if (file == NULL) {
        printf("File data/antrean.txt tidak dapat dibuka.\n");
        return 0;
    }

    char kode[5], pengguna[21], akhir;
    int baris = 1, berhasil = 1;
    while (1) {
        int hasil = fscanf(file, "%4[^/\r\n]/%20[^/\r\n]%c", kode, pengguna, &akhir);
        if (hasil == EOF)
            break;
        int akun = -1;
        if (hasil == 3)
            akun = cariAkun(data->akun, data->jumlahAkun, pengguna);
        if (hasil != 3 || akhir != '\n' || akun == -1 || data->akun[akun].peran != 'U' ||
            cariKodeBarang(data->barang, data->jumlahBarang, kode) == -1 ||
            jumlahDipinjam(data, kode, pengguna) != 0 || posisiPengajuan(data, kode, pengguna) != 0) {
            printf("Periksa data/antrean.txt baris %d.\n", baris);
            berhasil = 0;
            break;
        }
        if (!enqueue(data, kode, pengguna)) {
            printf("Memori tidak cukup untuk memuat antrean.\n");
            berhasil = 0;
            break;
        }
        baris++;
    }
    if (ferror(file))
        berhasil = 0;
    if (fclose(file) == EOF)
        berhasil = 0;
    return berhasil;
}

int simpanPengajuan(const Pengajuan *pengajuan)
{
    FILE *file = fopen("data/antrean.txt", "a");
    if (file == NULL)
        return 0;
    int hasil = fprintf(file, "%s/%s\n", pengajuan->kode, pengajuan->pengguna);
    if (fclose(file) == EOF || hasil < 0)
        return 0;
    return 1;
}

int fileAda(const char *nama)
{
    FILE *file = fopen(nama, "r");
    if (file == NULL)
        return 0;
    fclose(file);
    return 1;
}

int muatData(Data *data)
{
    if (muatAkun(data) == 0)
        return 0;
    if (muatBarang(data) == 0)
        return 0;
    if (fileAda("data/antrean.bak") || fileAda("data/peminjaman.bak") ||
        fileAda("data/antrean.tmp") || fileAda("data/peminjaman.tmp")) {
        printf("Transaksi belum bersih. Periksa .tmp dan .bak antrean/peminjaman di folder data.\n");
        return 0;
    }
    if (!muatPinjaman(data))
        return 0;
    return muatAntrean(data);
}

// ========== MENAMBAH DATA ==========
int simpanAkunBaru(const Akun *akun)
{
    FILE *file = fopen("data/akun.txt", "a");
    if (file == NULL)
        return 0;

    int hasilTulis = fprintf(file, "%s/%s/%s/%c\n", akun->pengguna, akun->nama,
                             akun->sandi, akun->peran);
    int hasilTutup = fclose(file);
    if (hasilTulis < 0 || hasilTutup == EOF)
        return 0;
    return 1;
}

int tulisBarang(FILE *file, const Barang *barang)
{
    int hasil = fprintf(file, "%s/%s/%s/%d\n", barang->kode, barang->nama,
                        barang->kategori, barang->total);
    if (hasil < 0)
        return 0;
    return 1;
}

int simpanBarangBaru(const Barang *barang)
{
    FILE *file = fopen("data/inventaris.txt", "a");
    if (file == NULL)
        return 0;
    int berhasil = tulisBarang(file, barang);
    if (fclose(file) == EOF)
        return 0;
    return berhasil;
}

// ========== MENULIS ULANG INVENTARIS ==========
int simpanInventaris(const Data *data)
{
    const char *nama = "data/inventaris.txt";
    const char *sementara = "data/inventaris.tmp";
    const char *cadangan = "data/inventaris.bak";

    if (fileAda(sementara) || fileAda(cadangan))
        return 0;
    FILE *file = fopen(sementara, "w");
    if (file == NULL)
        return 0;

    int berhasil = 1;
    for (int i = 0; i < data->jumlahBarang && berhasil == 1; i++)
        berhasil = tulisBarang(file, &data->barang[i]);
    if (fclose(file) == EOF)
        berhasil = 0;
    if (berhasil == 0) {
        remove(sementara);
        return 0;
    }

    // Pertahankan file lama sampai file baru terpasang.
    if (rename(nama, cadangan) != 0) {
        remove(sementara);
        return 0;
    }
    if (rename(sementara, nama) != 0) {
        rename(cadangan, nama);
        remove(sementara);
        return 0;
    }
    remove(cadangan);
    return 1;
}

// Persetujuan mengganti dua file bersama. Penolakan dan pengembalian hanya satu.
int simpanTransaksi(const Data *data, int ubahAntrean, int ubahPinjaman)
{
    const char *nama[] = {"data/antrean.txt", "data/peminjaman.txt"};
    const char *tmp[] = {"data/antrean.tmp", "data/peminjaman.tmp"};
    const char *bak[] = {"data/antrean.bak", "data/peminjaman.bak"};
    int ubah[] = {ubahAntrean, ubahPinjaman};
    int disiapkan[2] = {0}, dicadangkan[2] = {0}, terpasang[2] = {0};
    int berhasil = 1;

    for (int i = 0; i < 2; i++) {
        if (!ubah[i])
            continue;
        if (fileAda(tmp[i]) || fileAda(bak[i]))
            return 0;
        FILE *asal = fopen(nama[i], "r+");
        if (asal == NULL)
            return 0;
        if (fclose(asal) == EOF)
            return 0;
    }
    for (int i = 0; i < 2 && berhasil; i++) {
        if (!ubah[i])
            continue;
        FILE *file = fopen(tmp[i], "w");
        if (file == NULL) {
            berhasil = 0;
            break;
        }
        disiapkan[i] = 1;
        if (i == 0) {
            for (Pengajuan *p = data->head; p != NULL; p = p->next) {
                if (fprintf(file, "%s/%s\n", p->kode, p->pengguna) < 0)
                    berhasil = 0;
            }
        } else {
            for (int j = 0; j < data->jumlahPinjaman; j++) {
                const Pinjaman *p = &data->pinjaman[j];
                if (fprintf(file, "%03d/%s/%s\n", p->id, p->pengguna, p->kode) < 0)
                    berhasil = 0;
            }
        }
        if (fclose(file) == EOF)
            berhasil = 0;
    }
    for (int i = 0; i < 2 && berhasil; i++) {
        if (ubah[i]) {
            if (rename(nama[i], bak[i]) == 0)
                dicadangkan[i] = 1;
            else
                berhasil = 0;
        }
    }
    for (int i = 0; i < 2 && berhasil; i++) {
        if (ubah[i]) {
            if (rename(tmp[i], nama[i]) == 0)
                terpasang[i] = 1;
            else
                berhasil = 0;
        }
    }
    for (int i = 0; i < 2; i++) {
        if (berhasil && dicadangkan[i])
            remove(bak[i]);
        if (!berhasil) {
            if (terpasang[i])
                remove(nama[i]);
            if (dicadangkan[i] && rename(bak[i], nama[i]) != 0)
                printf("Periksa cadangan %s sebelum membuka aplikasi.\n", bak[i]);
            if (disiapkan[i] && !terpasang[i])
                remove(tmp[i]);
        }
    }
    return berhasil;
}
