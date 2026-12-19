#include "pinjam.h"
#include "tampilan.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void detail(const char *label, const char *isi)
{
    awalBaris();
    printf("%-19s | %s", label, isi);
    akhirBaris(22 + (int)strlen(isi));
}

void judulBarang()
{
    awalBaris();
    printf("%-5s | %-50s | %-24s | %6s | %9s", "Kode", "Nama alat", "Kategori", "Total", "Tersedia");
    akhirBaris(106);
    barisTeks("----------------------------------------------------------------------------------------------------------");
}

void cetakBarang(const Data *data, const Barang *barang)
{
    awalBaris();
    printf("%-5s | %-50s | %-24s | %6d | %9d",
           barang->kode, barang->nama, barang->kategori, barang->total,
           barang->total - jumlahDipinjam(data, barang->kode, ""));
    akhirBaris(106);
}

void halamanBarang(const Data *data, const char *judul, const Barang daftar[], int jumlah, int halaman)
{
    mulaiLayar(judul);
    judulBarang();
    int awal = (halaman - 1) * 10;
    for (int i = awal; i < awal + 10 && i < jumlah; i++)
        cetakBarang(data, &daftar[i]);
}

int isiKatalog(const Data *data, Barang hasil[], const char *kata, int pilihan)
{
    if (pilihan == 2 && kata[0] != '\0') {
        int posisi = cariKodeBarang(data->barang, data->jumlahBarang, kata);
        if (posisi == -1)
            return 0;
        hasil[0] = data->barang[posisi];
        return 1;
    }

    int jumlah = 0;
    for (int i = 0; i < data->jumlahBarang; i++) {
        if (kata[0] == '\0' || namaBarangCocok(data->barang[i].nama, kata)) {
            hasil[jumlah] = data->barang[i];
            jumlah++;
        }
    }
    if (pilihan == 3)
        urutkanBarang(hasil, jumlah);
    return jumlah;
}

void bukaKatalog(const Data *data, int pilihan)
{
    const char *judul[] = {"LIHAT DAN CARI NAMA ALAT", "CARI KODE ALAT", "ALAT MENURUT NAMA"};
    Barang hasil[100];
    char kata[51] = "", masukan[51] = "";
    int jumlah = isiKatalog(data, hasil, kata, pilihan);
    int halaman = 1;
    while (1) {
        halamanBarang(data, judul[pilihan - 1], hasil, jumlah, halaman);
        if (kata[0] != '\0') {
            barisTeks("");
            detail("Pencarian aktif", kata);
        }
        int totalHalaman = (jumlah + 9) / 10;
        if (jumlah == 0) {
            barisTengah("Alat tidak ditemukan. Masukkan pencarian lain.");
            totalHalaman = 1;
        } else {
            barisHalaman(halaman, totalHalaman);
        }
        barisTengah("Enter: cari  |  Panah: pindah halaman  |  *: semua alat  |  ESC: kembali");

        // Panah mempertahankan ketikan. Enter menjalankan pencarian baru.
        int halamanLama = halaman;
        inputPencarian(masukan, pilihan, &halaman, totalHalaman);
        if (halaman != halamanLama)
            continue;
        if (masukan[0] == '\0')
            return;
        if (strcmp(masukan, "*") == 0)
            kata[0] = '\0';
        else
            strcpy(kata, masukan);
        masukan[0] = '\0';
        jumlah = isiKatalog(data, hasil, kata, pilihan);
        halaman = 1;
    }
}

void menuKatalog(const Data *data)
{
    const char *menu[] = {"Lihat dan cari nama alat", "Cari kode alat", "Urutkan berdasarkan nama"};
    if (data->jumlahBarang == 0) {
        pemberitahuan("KATALOG ALAT", "Belum ada alat di inventaris.");
        return;
    }
    do {
        mulaiLayar("KATALOG ALAT");
        tampilMenu(menu, 3, "Kembali (ESC)");
        int pilihan = pilihMenu(3);
        if (pilihan == 0)
            return;
        bukaKatalog(data, pilihan);
    } while (1);
}

int pilihBarang(const Data *data, const char *judul, const char *pesan)
{
    if (data->jumlahBarang == 0) {
        mulaiLayar(judul);
        if (pesan != NULL)
            barisTengah(pesan);
        barisTengah("Belum ada alat di inventaris.");
        tungguKembali();
        return -1;
    }

    int totalHalaman = (data->jumlahBarang + 9) / 10;
    int halaman = 1;
    char kode[5] = "";
    const char *kesalahan = NULL;
    while (1) {
        halamanBarang(data, judul, data->barang, data->jumlahBarang, halaman);
        if (pesan != NULL)
            barisTengah(pesan);
        barisHalaman(halaman, totalHalaman);
        barisTengah("Enter: pilih kode  |  Panah: pindah halaman  |  ESC: kembali");

        int halamanLama = halaman;
        inputKode(kode, &halaman, totalHalaman, kesalahan);
        kesalahan = NULL;
        pesan = NULL;
        if (halaman != halamanLama)
            continue;
        if (kode[0] == '\0')
            return -1;
        int posisi = cariKodeBarang(data->barang, data->jumlahBarang, kode);
        if (posisi != -1)
            return posisi;
        kesalahan = "Kode alat tidak ditemukan. Coba kode lain.";
        kode[0] = '\0';
    }
}

int konfirmasi(const char *tindakan)
{
    const char *menu[] = {tindakan};
    tampilMenu(menu, 1, "Batal (ESC)");
    return pilihMenu(1);
}

int konfirmasiBarang(const Data *data, const char *judul, const char *tindakan, const Barang *barang)
{
    mulaiLayar(judul);
    judulBarang();
    cetakBarang(data, barang);
    return konfirmasi(tindakan);
}

void inputNamaBarang(const Data *data, Barang *barang)
{
    int x, y;
    kotakInput("Nama alat: ", 50, 50, &x, &y);
    akhirForm();
    while (1) {
        gotoxy(x, y);
        inputTeks(barang->nama, sizeof barang->nama);
        if (barang->nama[0] == '\0')
            return;

        int i = cariNamaBarang(data->barang, data->jumlahBarang, barang->nama);
        if (i == -1 || strcmp(data->barang[i].kode, barang->kode) == 0)
            return;
        pesanSalah("Nama sudah dipakai. Untuk menambah unit, ubah jumlah alat tersebut.");
        gotoxy(x, y);
        printf("%50s", "");
    }
}

void pilihKategori(char kategori[])
{
    const char *pilihan[] = {"Multimedia", "Presentasi", "Audio", "Aksesori", "Listrik", "Lainnya"};
    tampilMenu(pilihan, 6, "Batal (ESC)");
    int nomor = pilihMenu(6);
    if (nomor == 0)
        kategori[0] = '\0';
    else
        strcpy(kategori, pilihan[nomor - 1]);
}

int tambahBarang(Data *data)
{
    const char *pesan = NULL;
    const char *kesalahan = NULL;
    while (data->jumlahBarang < 100) {
        Barang baru = {0};
        mulaiLayar("TAMBAH ALAT");
        if (pesan != NULL)
            barisTengah(pesan);
        barisTengah("Kode diawali K dan tiga digit, misalnya K001. ESC untuk kembali.");
        inputKode(baru.kode, NULL, 0, kesalahan);
        pesan = NULL;
        kesalahan = NULL;
        if (baru.kode[0] == '\0')
            return 1;
        if (cariKodeBarang(data->barang, data->jumlahBarang, baru.kode) != -1) {
            kesalahan = "Kode sudah dipakai. Masukkan kode lain.";
            continue;
        }

        mulaiLayar("TAMBAH ALAT");
        detail("Kode", baru.kode);
        barisTengah("ESC untuk kembali ke Kelola Inventaris");
        inputNamaBarang(data, &baru);
        if (baru.nama[0] == '\0')
            return 1;

        mulaiLayar("PILIH KATEGORI");
        detail("Kode", baru.kode);
        detail("Nama alat", baru.nama);
        pilihKategori(baru.kategori);
        if (baru.kategori[0] == '\0')
            return 1;

        mulaiLayar("TAMBAH ALAT");
        detail("Nama alat", baru.nama);
        detail("Kategori", baru.kategori);
        barisTengah("Masukkan 1 sampai 999 unit. ESC untuk kembali.");
        inputJumlah("Jumlah unit: ", &baru.total);
        if (baru.total == 0)
            return 1;
        if (!konfirmasiBarang(data, "KONFIRMASI TAMBAH ALAT", "Simpan alat", &baru)) {
            pesan = "Penyimpanan dibatalkan. Masukkan kode alat berikutnya.";
            continue;
        }

        if (!simpanBarangBaru(&baru))
            return 0;
        data->barang[data->jumlahBarang] = baru;
        data->jumlahBarang++;
        pesan = "Alat berhasil disimpan.";
    }

    mulaiLayar("TAMBAH ALAT");
    if (pesan != NULL)
        barisTengah(pesan);
    barisTengah("Inventaris sudah penuh.");
    tungguKembali();
    return 1;
}

int isiPerubahanBarang(const Data *data, Barang *hasil)
{
    const char *menu[] = {"Ubah nama alat", "Ubah kategori", "Ubah jumlah unit"};
    mulaiLayar("PILIH KOLOM YANG AKAN DIUBAH");
    judulBarang();
    cetakBarang(data, hasil);
    tampilMenu(menu, 3, "Kembali (ESC)");
    int pilihan = pilihMenu(3);
    if (pilihan == 0)
        return 0;

    mulaiLayar(menu[pilihan - 1]);
    judulBarang();
    cetakBarang(data, hasil);
    barisTengah("ESC untuk membatalkan perubahan.");
    if (pilihan == 1) {
        inputNamaBarang(data, hasil);
        if (hasil->nama[0] == '\0')
            return 0;
    } else if (pilihan == 2) {
        pilihKategori(hasil->kategori);
        if (hasil->kategori[0] == '\0')
            return 0;
    } else {
        inputJumlah("Jumlah baru: ", &hasil->total);
        if (hasil->total == 0)
            return 0;
    }
    return 1;
}

int ubahBarang(Data *data)
{
    const char *pesan = NULL;
    do {
        int posisi = pilihBarang(data, "PILIH ALAT YANG AKAN DIUBAH", pesan);
        if (posisi == -1)
            return 1;

        // Edit salinan agar pembatalan tidak mengubah inventaris.
        Barang lama = data->barang[posisi];
        Barang hasil = lama;
        if (!isiPerubahanBarang(data, &hasil)) {
            pesan = "Perubahan dibatalkan. Pilih kode alat berikutnya.";
            continue;
        }
        if (hasil.total < jumlahDipinjam(data, hasil.kode, "")) {
            pesan = "Jumlah baru kurang dari unit yang sedang dipinjam.";
            continue;
        }
        if (strcmp(hasil.nama, lama.nama) == 0 && strcmp(hasil.kategori, lama.kategori) == 0 &&
            hasil.total == lama.total) {
            pesan = "Data tetap sama. Tidak ada perubahan yang disimpan.";
            continue;
        }
        if (!konfirmasiBarang(data, "KONFIRMASI PERUBAHAN", "Simpan perubahan", &hasil)) {
            pesan = "Perubahan dibatalkan. Pilih kode alat berikutnya.";
            continue;
        }

        data->barang[posisi] = hasil;
        if (simpanInventaris(data) == 0)
            return 0;
        pesan = "Perubahan berhasil disimpan. Pilih kode alat berikutnya.";
    } while (1);
}

int hapusBarang(Data *data)
{
    const char *pesan = NULL;
    do {
        int posisi = pilihBarang(data, "PILIH ALAT YANG AKAN DIHAPUS", pesan);
        if (posisi == -1)
            return 1;
        if (jumlahDipinjam(data, data->barang[posisi].kode, "") > 0) {
            pesan = "Alat masih dipinjam.";
            continue;
        }
        if (posisiPengajuan(data, data->barang[posisi].kode, "") != 0) {
            pesan = "Alat masih memiliki pengajuan.";
            continue;
        }
        if (konfirmasiBarang(data, "KONFIRMASI HAPUS ALAT", "Hapus alat", &data->barang[posisi]) == 0) {
            pesan = "Penghapusan dibatalkan. Pilih kode alat berikutnya.";
            continue;
        }

        for (int i = posisi; i < data->jumlahBarang - 1; i++)
            data->barang[i] = data->barang[i + 1];
        data->jumlahBarang--;
        if (simpanInventaris(data) == 0)
            return 0;
        pesan = "Alat berhasil dihapus. Pilih kode alat berikutnya.";
    } while (1);
}

int menuInventaris(Data *data)
{
    const char *menu[] = {"Katalog alat", "Tambah alat", "Ubah alat", "Hapus alat"};
    do {
        mulaiLayar("KELOLA INVENTARIS");
        tampilMenu(menu, 4, "Kembali (ESC)");
        int pilihan = pilihMenu(4);
        switch (pilihan) {
            case 0:
                return 1;
            case 1:
                menuKatalog(data);
                break;
            case 2:
                if (tambahBarang(data) == 0)
                    return 0;
                break;
            case 3:
                if (ubahBarang(data) == 0)
                    return 0;
                break;
            case 4:
                if (hapusBarang(data) == 0)
                    return 0;
                break;
        }
    } while (1);
}

int login(const Akun akun[], int jumlah, int *percobaanHabis)
{
    const char *nomor[] = {"Percobaan 1 dari 3", "Percobaan 2 dari 3", "Percobaan 3 dari 3"};
    char pengguna[21], sandi[20];
    int xUser, yUser, xSandi, ySandi;
    *percobaanHabis = 0;

    for (int i = 0; i < 3; i++) {
        mulaiLayar("LOGIN");
        barisTengah(nomor[i]);
        barisTeks("");
        kotakInput("Username   : ", 20, 20, &xUser, &yUser);
        kotakInput("Kata sandi : ", 19, 20, &xSandi, &ySandi);
        barisTeks("");
        barisTengah("ESC untuk kembali");
        akhirForm();

        gotoxy(xUser, yUser);
        if (i > 0)
            pesanSalah("Username atau kata sandi salah. Silakan coba lagi.");
        pengguna[0] = '\0';
        inputNamaAkun(pengguna);
        if (pengguna[0] == '\0')
            return -1;

        gotoxy(xSandi, ySandi);
        inputPassword(sandi, 0);
        if (sandi[0] == '\0')
            return -1;

        // Cari setelah kedua isian lengkap. Indeks 0 adalah akun pertama.
        int indeks = cariAkun(akun, jumlah, pengguna);
        if (indeks != -1 && strcmp(akun[indeks].sandi, sandi) == 0)
            return indeks;
    }
    *percobaanHabis = 1;
    return -1;
}

// ========== DAFTAR AKUN ==========
int daftarAkun(Data *data)
{
    if (data->jumlahAkun >= 100) {
        pemberitahuan("DAFTAR USER", "Kapasitas akun sudah penuh.");
        return 1;
    }

    Akun baru = {0};
    baru.peran = 'U';
    char ulang[20];
    // Simpan posisi keempat isian agar koreksi tidak menghapus isian lain.
    int x[4], y[4];
    mulaiLayar("DAFTAR USER");
    barisTengah("Username 4-20 karakter. Sandi 6-19 karakter dengan huruf dan angka.");
    barisTeks("");
    kotakInput("Nama lengkap      : ", 50, 50, &x[0], &y[0]);
    kotakInput("Username          : ", 20, 50, &x[1], &y[1]);
    kotakInput("Kata sandi        : ", 19, 50, &x[2], &y[2]);
    kotakInput("Konfirmasi sandi  : ", 19, 50, &x[3], &y[3]);
    barisTeks("");
    barisTengah("ESC untuk membatalkan pendaftaran");
    akhirForm();

    gotoxy(x[0], y[0]);
    inputNamaLengkap(baru.nama);
    if (baru.nama[0] == '\0')
        return 1;

    do {
        gotoxy(x[1], y[1]);
        inputNamaAkun(baru.pengguna);
        if (baru.pengguna[0] == '\0')
            return 1;
        if (strlen(baru.pengguna) < 4) {
            pesanSalah("Username baru minimal 4 karakter.");
            continue;
        }
        if (cariAkun(data->akun, data->jumlahAkun, baru.pengguna) == -1)
            break;
        pesanSalah("Username sudah dipakai.");
        baru.pengguna[0] = '\0';
        gotoxy(x[1], y[1]);
        printf("%20s", "");
    } while (1);

    do {
        gotoxy(x[2], y[2]);
        inputPassword(baru.sandi, 1);
        if (baru.sandi[0] == '\0')
            return 1;
        gotoxy(x[3], y[3]);
        inputPassword(ulang, 0);
        if (ulang[0] == '\0')
            return 1;
        if (strcmp(ulang, baru.sandi) == 0)
            break;
        pesanSalah("Kata sandi berbeda. Isi kembali kedua isian sandi.");
        for (int i = 2; i <= 3; i++) {
            gotoxy(x[i], y[i]);
            printf("%19s", "");
        }
    } while (1);

    if (simpanAkunBaru(&baru) == 0)
        return 0;
    data->akun[data->jumlahAkun] = baru;
    data->jumlahAkun++;
    pemberitahuan("DAFTAR USER", "Akun User tersimpan. Silakan login.");
    return 1;
}

int menuAkun(Data *data, int indeks)
{
    const char *menuAdmin[] = {"Kelola inventaris", "Pengajuan peminjaman", "Pinjaman aktif dan pengembalian"};
    const char *menuUser[] = {"Katalog alat", "Ajukan peminjaman", "Pengajuan saya", "Pinjaman saya"};
    char peran = data->akun[indeks].peran;
    do {
        if (peran == 'A')
            mulaiLayar("SYNTAX PINJAM - ADMIN");
        else
            mulaiLayar("SYNTAX PINJAM - USER");
        detail("Nama", data->akun[indeks].nama);
        if (peran == 'A')
            tampilMenu(menuAdmin, 3, "Keluar akun (ESC)");
        else
            tampilMenu(menuUser, 4, "Keluar akun (ESC)");

        int pilihan = pilihMenu(peran == 'A' ? 3 : 4);
        if (pilihan == 0) {
            mulaiLayar("KONFIRMASI KELUAR AKUN");
            barisTengah("Apakah Anda yakin ingin keluar dari akun?");
            if (konfirmasi("Ya, keluar akun"))
                return 1;
        } else if (peran == 'A') {
            if (pilihan == 2 && !lihatPengajuan(data, ""))
                return 0;
            if (pilihan == 3 && !lihatPinjaman(data, ""))
                return 0;
            if (pilihan == 1 && !menuInventaris(data))
                return 0;
        } else if (pilihan == 1) {
            menuKatalog(data);
        } else if (pilihan == 2) {
            if (!ajukanPeminjaman(data, data->akun[indeks].pengguna))
                return 0;
        } else if (pilihan == 3) {
            lihatPengajuan(data, data->akun[indeks].pengguna);
        } else {
            lihatPinjaman(data, data->akun[indeks].pengguna);
        }
    } while (1);
}

void tampilLogoAwal()
{
    barisTengah("+=======================================================================+");
    barisTengah("|   ____              _               ____  _        _                  |");
    barisTengah("|  / ___| _   _ _ __ | |_ __ ___  __ |  _ \\(_)_ __  (_) __ _ _ __ ___   |");
    barisTengah("|  \\___ \\| | | | '_ \\| __/ _` \\ \\/ / | |_) | | '_ \\ | |/ _` | '_ ` _ \\  |");
    barisTengah("|   ___) | |_| | | | | || (_| |>  <  |  __/| | | | || | (_| | | | | | | |");
    barisTengah("|  |____/ \\__, |_| |_|\\__\\__,_/_/\\_\\ |_|   |_|_| |_|/ |\\__,_|_| |_| |_| |");
    barisTengah("|         |___/                                   |__/                  |");
    barisTengah("+=======================================================================+");
}

int main()
{
    Data data = {0};
    if (muatData(&data) == 0) {
        kosongkanAntrean(&data);
        printf("Tekan Enter untuk menutup aplikasi.\n");
        while (bacaTombol() != 13) {
            printf("\a");
        }
        return 1;
    }

    const char *menu[] = {"Login", "Daftar"};
    int berhasil = 1;
    int percobaanHabis = 0;
    do {
        mulaiLayar("");
        tampilLogoAwal();
        barisTengah("Sistem Peminjaman Inventaris");
        tampilMenu(menu, 2, "Keluar (ESC)");
        if (percobaanHabis) {
            pesanSalah("Login gagal 3 kali. Anda kembali ke halaman awal.");
            percobaanHabis = 0;
        }
        int pilihan = pilihMenu(2);
        switch (pilihan) {
            case 0:
                mulaiLayar("KONFIRMASI KELUAR APLIKASI");
                barisTengah("Apakah Anda yakin ingin keluar dari aplikasi?");
                if (konfirmasi("Ya, keluar aplikasi")) {
                    kosongkanAntrean(&data);
                    system("cls");
                    printf("Program selesai.\n");
                    return 0;
                }
                break;
            case 1: {
                int indeks = login(data.akun, data.jumlahAkun, &percobaanHabis);
                if (indeks != -1)
                    berhasil = menuAkun(&data, indeks);
                break;
            }
            case 2:
                berhasil = daftarAkun(&data);
                break;
        }
    } while (berhasil == 1);

    kosongkanAntrean(&data);
    pemberitahuanSalah("PENYIMPANAN GAGAL", "Periksa file data sebelum menjalankan program lagi.");
    return 1;
}
