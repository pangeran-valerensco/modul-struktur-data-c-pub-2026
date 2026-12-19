#include "syntax.h"
#include "tampilan.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void detail(const char *label, const char *nilai)
{
    awalBaris();
    printf("%-15s | %s", label, nilai);
    akhirBaris(18 + (int)strlen(nilai));
}

void garisTabel()
{
    barisTeks("----------------------------------------------------------------------------------------------------------");
}

void judulPengurus()
{
    awalBaris();
    printf("%-10s | %-42s | %-20s | %-25s", "ID", "Nama", "Jabatan", "Divisi");
    akhirBaris(106);
    garisTabel();
}

void cetakPengurus(const Pengurus *orang)
{
    awalBaris();
    printf("%-10d | %-42.42s | %-20.20s | %-25.25s",
           orang->id, orang->nama, orang->jabatan, orang->divisi);
    akhirBaris(106);
}

void judulKegiatan()
{
    awalBaris();
    printf("%-10s | %-60s | %-10s | %-17s", "ID", "Nama kegiatan", "Tanggal", "Kuota");
    akhirBaris(106);
    garisTabel();
}

void cetakKegiatan(const Kegiatan *kegiatan)
{
    awalBaris();
    printf("%-10d | %-60s | %-10s | %-17d", kegiatan->id, kegiatan->nama,
           kegiatan->tanggal, kegiatan->kuota);
    akhirBaris(106);
}

void judulPenugasan()
{
    awalBaris();
    printf("%-10s | %-35s | %-24s | %-18s | %-7s",
           "ID", "Nama", "Jabatan / Divisi", "Tugas", "Status");
    akhirBaris(106);
    garisTabel();
}

void cetakPenugasan(const Pengurus *orang, const char *tugas, int menunggu)
{
    const char *status = "Petugas";
    if (menunggu == 1)
        status = "Tunggu";
    awalBaris();
    printf("%-10d | %-35.35s | %-24.24s | %-18.18s | %-7s",
           orang->id, orang->nama, orang->jabatan, tugas, status);
    akhirBaris(106);

    const char *sisaNama = "";
    const char *sisaTugas = "";
    if (strlen(orang->nama) > 35)
        sisaNama = orang->nama + 35;
    if (strlen(tugas) > 18)
        sisaTugas = tugas + 18;
    awalBaris();
    printf("%-10s | %-35.35s | %-24.24s | %-18.18s | %-7s",
           "", sisaNama, orang->divisi, sisaTugas, "");
    akhirBaris(106);
    if (strlen(tugas) > 36 || strlen(orang->divisi) > 24) {
        const char *sisaDivisi = "";
        sisaTugas = "";
        if (strlen(orang->divisi) > 24)
            sisaDivisi = orang->divisi + 24;
        if (strlen(tugas) > 36)
            sisaTugas = tugas + 36;
        awalBaris();
        printf("%-10s | %-35s | %-24.24s | %-18.18s | %-7s",
               "", "", sisaDivisi, sisaTugas, "");
        akhirBaris(106);
    }
    if (strlen(tugas) > 54) {
        awalBaris();
        printf("%-10s | %-35s | %-24s | %-18.18s | %-7s", "", "", "", tugas + 54, "");
        akhirBaris(106);
    }
}

int namaMengandung(const char *nama, const char *kata)
{
    for (const char *awal = nama; *awal; awal++) {
        const char *huruf = awal;
        const char *cari = kata;
        while (*huruf && *cari &&
               tolower((unsigned char)*huruf) == tolower((unsigned char)*cari)) {
            huruf++;
            cari++;
        }
        if (!*cari)
            return 1;
    }
    return 0;
}

void daftarPengurus(const char *judul, BarisRekap daftar[], int jumlah)
{
    if (!jumlah) {
        pemberitahuan(judul, "Pengurus tidak ditemukan.");
        return;
    }
    int halaman = 1;
    int total = (jumlah + 9) / 10;
    while (halaman) {
        mulaiLayar(judul);
        judulPengurus();
        int awal = (halaman - 1) * 10;
        for (int i = awal; i < awal + 10 && i < jumlah; i++)
            cetakPengurus(daftar[i].pengurus);
        halaman = pilihHalaman(halaman, total);
    }
}

void daftarPerDivisi(BarisRekap daftar[], int jumlah)
{
    if (!jumlah) {
        pemberitahuan("PENGURUS PER DIVISI", "Daftar pengurus kosong.");
        return;
    }

    int awalHalaman[100], akhirHalaman[100];
    int total = 0;
    for (int awal = 0; awal < jumlah;) {
        int akhir = awal + 1;
        while (akhir < jumlah && akhir < awal + 10 &&
               strcmp(daftar[awal].pengurus->divisi, daftar[akhir].pengurus->divisi) == 0)
            akhir++;
        awalHalaman[total] = awal;
        akhirHalaman[total++] = akhir;
        awal = akhir;
    }
    int halaman = 1;
    while (halaman) {
        int awal = awalHalaman[halaman - 1];
        mulaiLayar("PENGURUS PER DIVISI");
        barisTengah(daftar[awal].pengurus->divisi);
        barisTeks("");
        judulPengurus();
        for (int i = awal; i < akhirHalaman[halaman - 1]; i++)
            cetakPengurus(daftar[i].pengurus);
        halaman = pilihHalaman(halaman, total);
    }
}

void menuPengurus(const Data *data)
{
    const char *menu[] = {"Urut menurut nama", "Urut menurut divisi", "Cari nama", "Cari ID"};
    while (1) {
        mulaiLayar("DAFTAR DAN CARI PENGURUS");
        tampilMenu(menu, 4, "Kembali (ESC)");
        int pilihan = pilihMenu(4, 1);
        if (!pilihan)
            return;

        BarisRekap daftar[100] = {0};
        int jumlah = 0;
        if (pilihan == 1 || pilihan == 2) {
            for (int i = 0; i < data->jumlahPengurus; i++)
                daftar[jumlah++].pengurus = &data->pengurus[i];
            urutkanRekap(daftar, jumlah, pilihan == 2);
            if (pilihan == 1)
                daftarPengurus("PENGURUS MENURUT NAMA", daftar, jumlah);
            else
                daftarPerDivisi(daftar, jumlah);
        } else if (pilihan == 3) {
            char kata[61];
            mulaiLayar("CARI NAMA PENGURUS");
            barisTengah("Masukkan potongan nama pengurus. ESC untuk kembali.");
            inputTeks("Nama: ", kata, sizeof kata);
            if (kata[0] == '\0')
                continue;
            for (int i = 0; i < data->jumlahPengurus; i++) {
                if (namaMengandung(data->pengurus[i].nama, kata))
                    daftar[jumlah++].pengurus = &data->pengurus[i];
            }
            daftarPengurus("HASIL PENCARIAN NAMA", daftar, jumlah);
        } else {
            mulaiLayar("CARI ID PENGURUS");
            barisTengah("Ketik angka di kolom ID pengurus. ESC untuk kembali.");
            int id = bacaNomor("ID pengurus: ", 1, 2147483647);
            if (id == 0)
                continue;
            const Pengurus *orang = cariPengurus(data, id);
            if (orang)
                daftar[jumlah++].pengurus = orang;
            daftarPengurus("HASIL PENCARIAN ID", daftar, jumlah);
        }
    }
}

void halamanKegiatan(const Data *data, const char *judul, int halaman)
{
    mulaiLayar(judul);
    judulKegiatan();
    int awal = (halaman - 1) * 10;
    for (int i = awal; i < awal + 10 && i < data->jumlahKegiatan; i++)
        cetakKegiatan(&data->kegiatan[i]);
}

void daftarKegiatan(const Data *data)
{
    if (!data->jumlahKegiatan) {
        pemberitahuan("DAFTAR KEGIATAN", "Belum ada kegiatan.");
        return;
    }
    int halaman = 1;
    int total = (data->jumlahKegiatan + 9) / 10;
    while (halaman) {
        halamanKegiatan(data, "DAFTAR KEGIATAN", halaman);
        halaman = pilihHalaman(halaman, total);
    }
}

Kegiatan *pilihKegiatan(Data *data, const char *judul)
{
    if (!data->jumlahKegiatan) {
        pemberitahuan(judul, "Belum ada kegiatan.");
        return NULL;
    }
    int halaman = 1;
    int total = (data->jumlahKegiatan + 9) / 10;
    while (halaman) {
        halamanKegiatan(data, judul, halaman);
        if (total > 1) {
            int navigasi = pilihDaftar(halaman, total);
            if (navigasi >= 0) {
                halaman = navigasi;
                continue;
            }
            halamanKegiatan(data, judul, halaman);
        }
        barisTengah("Ketik angka pada kolom ID kegiatan. ESC untuk kembali.");
        int id = bacaNomor("ID kegiatan: ", 1, 2147483647);
        if (id == 0)
            return NULL;
        Kegiatan *kegiatan = cariKegiatan(data, id);
        if (kegiatan)
            return kegiatan;
        pemberitahuanSalah(judul, "ID kegiatan tidak ditemukan. Periksa kembali kolom ID.");
    }
    return NULL;
}

int formKegiatan(Kegiatan *hasil, const char *judul)
{
    mulaiLayar(judul);
    if (hasil->nama[0])
        detail("Nama saat ini", hasil->nama);
    barisTengah("ESC untuk membatalkan formulir.");
    inputTeks("Nama kegiatan: ", hasil->nama, sizeof hasil->nama);
    if (hasil->nama[0] == '\0')
        return 0;

    mulaiLayar(judul);
    detail("Nama kegiatan", hasil->nama);
    if (hasil->tanggal[0])
        detail("Tanggal lama", hasil->tanggal);
    barisTengah("Gunakan format YYYY-MM-DD. ESC untuk membatalkan formulir.");
    inputTanggal("Tanggal: ", hasil->tanggal);
    if (hasil->tanggal[0] == '\0')
        return 0;
    return 1;
}

int tambahKegiatan(Data *data)
{
    int terbesar = 0;
    for (int i = 0; i < data->jumlahKegiatan; i++) {
        if (data->kegiatan[i].id > terbesar)
            terbesar = data->kegiatan[i].id;
    }
    if (data->jumlahKegiatan >= 100 || terbesar == 2147483647) {
        pemberitahuan("TAMBAH KEGIATAN", "Kapasitas kegiatan sudah penuh.");
        return 1;
    }

    Kegiatan baru = {0};
    baru.id = terbesar + 1;
    if (!formKegiatan(&baru, "TAMBAH KEGIATAN"))
        return 1;
    mulaiLayar("TAMBAH KEGIATAN");
    detail("Nama kegiatan", baru.nama);
    detail("Tanggal", baru.tanggal);
    barisTengah("Masukkan kuota 1 sampai 100. ESC untuk membatalkan formulir.");
    baru.kuota = bacaNomor("Kuota: ", 1, 100);
    if (baru.kuota == 0)
        return 1;

    if (!simpanKegiatanBaru(&baru))
        return 0;
    data->kegiatan[data->jumlahKegiatan++] = baru;
    mulaiLayar("KEGIATAN TERSIMPAN");
    judulKegiatan();
    cetakKegiatan(&baru);
    tungguKembali();
    return 1;
}

int menuKegiatan(Data *data)
{
    const char *menu[] = {"Tampilkan kegiatan", "Tambah kegiatan", "Ubah kegiatan", "Hapus kegiatan"};
    while (1) {
        mulaiLayar("KELOLA KEGIATAN");
        tampilMenu(menu, 4, "Kembali (ESC)");
        int pilihan = pilihMenu(4, 1);
        if (!pilihan)
            return 1;
        if (pilihan == 1) {
            daftarKegiatan(data);
            continue;
        }
        if (pilihan == 2) {
            if (!tambahKegiatan(data))
                return 0;
            continue;
        }

        const char *judul = "PILIH KEGIATAN UNTUK DIHAPUS";
        if (pilihan == 3)
            judul = "PILIH KEGIATAN UNTUK DIUBAH";
        Kegiatan *kegiatan = pilihKegiatan(data, judul);
        if (!kegiatan)
            continue;
        if (pilihan == 3) {
            Kegiatan hasil = *kegiatan;
            if (!formKegiatan(&hasil, "UBAH KEGIATAN"))
                continue;
            *kegiatan = hasil;
            if (!simpanKegiatan(data))
                return 0;
            mulaiLayar("PERUBAHAN KEGIATAN TERSIMPAN");
            judulKegiatan();
            cetakKegiatan(kegiatan);
            tungguKembali();
            continue;
        }

        mulaiLayar("KONFIRMASI HAPUS KEGIATAN");
        judulKegiatan();
        cetakKegiatan(kegiatan);
        if (kegiatan->petugas || kegiatan->front) {
            barisTeks("Lepas petugas dan kosongkan daftar tunggu melalui Kelola Penugasan terlebih dahulu.");
            tungguKembali();
            continue;
        }
        barisTengah("1. Hapus kegiatan di atas  |  0 atau ESC: batal");
        if (pilihMenu(1, 1) != 1)
            continue;

        int posisi = 0;
        while (&data->kegiatan[posisi] != kegiatan)
            posisi++;
        for (int i = posisi; i < data->jumlahKegiatan - 1; i++)
            data->kegiatan[i] = data->kegiatan[i + 1];
        data->jumlahKegiatan--;
        if (!simpanKegiatan(data))
            return 0;
        pemberitahuan("HAPUS KEGIATAN", "Kegiatan berhasil dihapus.");
    }
}


int daftarPenugasan(const Data *data, const Kegiatan *kegiatan, BarisRekap daftar[])
{
    int jumlah = 0;
    for (const Penugasan *node = kegiatan->petugas; node; node = node->next) {
        daftar[jumlah].pengurus = cariPengurus(data, node->idPengurus);
        daftar[jumlah++].tugas = node->tugas;
    }
    for (const Penugasan *node = kegiatan->front; node; node = node->next) {
        daftar[jumlah].pengurus = cariPengurus(data, node->idPengurus);
        daftar[jumlah++].tugas = node->tugas;
    }
    return jumlah;
}

void halamanPenugasan(const Kegiatan *kegiatan, const char *judul, BarisRekap daftar[],
                      int jumlah, int aktif, int halaman)
{
    mulaiLayar(judul);
    detail("Kegiatan", kegiatan->nama);
    judulPenugasan();
    int awal = (halaman - 1) * 3;
    for (int i = awal; i < awal + 3 && i < jumlah; i++)
        cetakPenugasan(daftar[i].pengurus, daftar[i].tugas, i >= aktif);
}

void halamanCalon(const Data *data, const Kegiatan *kegiatan, int halaman)
{
    mulaiLayar("PILIH PENGURUS UNTUK DITUGASKAN");
    detail("Kegiatan", kegiatan->nama);
    judulPengurus();
    int awal = (halaman - 1) * 10;
    for (int i = awal; i < awal + 10 && i < data->jumlahPengurus; i++)
        cetakPengurus(&data->pengurus[i]);
}

const Pengurus *pilihPengurusPenugasan(const Data *data, const Kegiatan *kegiatan, int pilihan)
{
    int tambah = 0, jumlah, ukuranHalaman;
    const char *judul;
    BarisRekap daftar[100];

    if (pilihan == 1) {
        tambah = 1;
        judul = "TAMBAH PENUGASAN";
        jumlah = data->jumlahPengurus;
        ukuranHalaman = 10;
    } else {
        judul = "LEPAS PENUGASAN";
        if (pilihan == 2)
            judul = "UBAH TUGAS";
        jumlah = daftarPenugasan(data, kegiatan, daftar);
        ukuranHalaman = 3;
    }

    if (jumlah == 0) {
        if (tambah == 1)
            pemberitahuan(judul, "Daftar pengurus kosong.");
        else
            pemberitahuan(judul, "Kegiatan ini belum mempunyai penugasan.");
        return NULL;
    }

    int aktif = hitungPetugas(kegiatan);
    int total = (jumlah + ukuranHalaman - 1) / ukuranHalaman;
    int halaman = 1;
    while (halaman) {
        if (tambah)
            halamanCalon(data, kegiatan, halaman);
        else
            halamanPenugasan(kegiatan, judul, daftar, jumlah, aktif, halaman);
        if (total > 1) {
            int navigasi = pilihDaftar(halaman, total);
            if (navigasi >= 0) {
                halaman = navigasi;
                continue;
            }
            if (tambah)
                halamanCalon(data, kegiatan, halaman);
            else
                halamanPenugasan(kegiatan, judul, daftar, jumlah, aktif, halaman);
        }
        barisTengah("Ketik angka pada kolom ID pengurus. ESC untuk kembali.");
        int id = bacaNomor("ID pengurus: ", 1, 2147483647);
        if (id == 0)
            return NULL;

        const Pengurus *orang = cariPengurus(data, id);
        Penugasan *node = cariPenugasan(kegiatan, id);
        if (!orang)
            pemberitahuanSalah(judul, "ID pengurus tidak ditemukan.");
        else if (tambah && node)
            pemberitahuanSalah(judul, "Pengurus ini sudah menjadi petugas atau ada dalam daftar tunggu.");
        else if (!tambah && !node)
            pemberitahuanSalah(judul, "ID itu belum punya penugasan pada kegiatan yang dipilih.");
        else
            return orang;
    }
    return NULL;
}

int lepasDenganKonfirmasi(Data *data, Kegiatan *kegiatan, const Pengurus *orang, Penugasan *node)
{
    mulaiLayar("KONFIRMASI LEPAS PENUGASAN");
    detail("Kegiatan", kegiatan->nama);
    int menunggu = 0;
    for (Penugasan *tunggu = kegiatan->front; tunggu; tunggu = tunggu->next) {
        if (tunggu == node)
            menunggu = 1;
    }
    judulPenugasan();
    cetakPenugasan(orang, node->tugas, menunggu);
    barisTengah("1. Lepas penugasan di atas  |  0 atau ESC: batal");
    if (pilihMenu(1, 1) != 1)
        return 1;

    const Pengurus *pengganti = NULL;
    if (!menunggu && kegiatan->front)
        pengganti = cariPengurus(data, kegiatan->front->idPengurus);
    lepasPenugasan(kegiatan, orang->id);
    if (!simpanSemuaPenugasan(data))
        return 0;

    mulaiLayar("PENUGASAN DILEPAS");
    detail("Kegiatan", kegiatan->nama);
    detail("Dilepas", orang->nama);
    if (pengganti) {
        barisTeks("Pengurus pertama pada daftar tunggu sekarang bertugas.");
        detail("Petugas baru", pengganti->nama);
        detail("Divisi", pengganti->divisi);
    }
    tungguKembali();
    return 1;
}

int menuPenugasan(Data *data)
{
    const char *menu[] = {"Tambah penugasan", "Ubah tugas", "Lepas penugasan"};
    while (1) {
        mulaiLayar("KELOLA PENUGASAN");
        tampilMenu(menu, 3, "Kembali (ESC)");
        int pilihan = pilihMenu(3, 1);
        if (!pilihan)
            return 1;
        Kegiatan *kegiatan = pilihKegiatan(data, menu[pilihan - 1]);
        if (!kegiatan)
            continue;
        const Pengurus *orang = pilihPengurusPenugasan(data, kegiatan, pilihan);
        if (!orang)
            continue;

        Penugasan *node = cariPenugasan(kegiatan, orang->id);
        if (pilihan == 3) {
            if (!lepasDenganKonfirmasi(data, kegiatan, orang, node))
                return 0;
            continue;
        }

        mulaiLayar(menu[pilihan - 1]);
        detail("Kegiatan", kegiatan->nama);
        detail("Nama pengurus", orang->nama);
        detail("Jabatan", orang->jabatan);
        detail("Divisi", orang->divisi);
        if (node)
            detail("Tugas saat ini", node->tugas);
        barisTengah("Masukkan uraian tugas. ESC untuk batal.");
        char tugas[61];
        inputTeks("Tugas: ", tugas, sizeof tugas);
        if (tugas[0] == '\0')
            continue;

        if (pilihan == 2) {
            strcpy(node->tugas, tugas);
            if (!simpanSemuaPenugasan(data))
                return 0;
            pemberitahuan("UBAH TUGAS", "Perubahan tugas tersimpan.");
            continue;
        }

        int menunggu = hitungPetugas(kegiatan) >= kegiatan->kuota;
        if (!tambahPenugasan(kegiatan, orang->id, tugas, menunggu)) {
            pemberitahuan("TAMBAH PENUGASAN", "Memori tidak cukup. Penugasan gagal ditambah.");
            continue;
        }
        node = cariPenugasan(kegiatan, orang->id);
        if (!simpanPenugasanBaru(kegiatan, node, menunggu))
            return 0;
        if (menunggu == 1)
            pemberitahuan("TAMBAH PENUGASAN", "Kuota penuh. Pengurus masuk daftar tunggu.");
        else
            pemberitahuan("TAMBAH PENUGASAN", "Petugas tersimpan.");
    }
}

void menuRekap(Data *data)
{
    const char *menu[] = {"Urut petugas menurut nama", "Urut petugas menurut divisi"};
    while (1) {
        Kegiatan *kegiatan = pilihKegiatan(data, "PILIH KEGIATAN UNTUK MELIHAT REKAP");
        if (!kegiatan)
            return;
        BarisRekap daftar[100];
        int jumlah = daftarPenugasan(data, kegiatan, daftar);
        if (!jumlah) {
            pemberitahuan("REKAP KEGIATAN", "Belum ada penugasan pada kegiatan ini.");
            continue;
        }

        mulaiLayar("URUTKAN REKAP");
        detail("Kegiatan", kegiatan->nama);
        tampilMenu(menu, 2, "Kembali (ESC)");
        int pilihan = pilihMenu(2, 1);
        if (!pilihan)
            continue;

        int aktif = hitungPetugas(kegiatan);
        urutkanRekap(daftar, aktif, pilihan == 2);
        int halaman = 1;
        int total = (jumlah + 2) / 3;
        while (halaman) {
            halamanPenugasan(kegiatan, "REKAP KEGIATAN", daftar, jumlah, aktif, halaman);
            barisTeks("");
            awalBaris();
            printf("Petugas: %3d dari %-3d kuota | Daftar tunggu: %-3d", aktif, kegiatan->kuota, jumlah - aktif);
            akhirBaris(48);
            halaman = pilihHalaman(halaman, total);
        }
    }
}

const Akun *login(const Data *data)
{
    char nama[21], sandi[20];
    mulaiLayar("LOGIN");
    barisTengah("Masukkan nama akun untuk membuka menu Anda. ESC untuk kembali.");
    inputNamaAkun("Nama akun: ", nama);
    if (nama[0] == '\0')
        return NULL;
    mulaiLayar("LOGIN");
    detail("Nama akun", nama);
    barisTengah("ESC: batal dan kembali ke halaman depan.");
    inputPassword("Kata sandi: ", sandi);
    if (sandi[0] == '\0')
        return NULL;

    const Akun *akun = cariAkun(data, nama);
    if (akun && strcmp(akun->sandi, sandi) == 0)
        return akun;
    pemberitahuanSalah("LOGIN", "Nama akun atau kata sandi salah.");
    return NULL;
}

int daftarAkun(Data *data)
{
    if (data->jumlahAkun >= 100) {
        pemberitahuan("DAFTAR AKUN", "Kapasitas akun sudah penuh.");
        return 1;
    }
    Akun baru = {0};
    baru.peran = 'U';
    mulaiLayar("DAFTAR AKUN USER");
    barisTengah("Gunakan huruf, angka atau garis bawah. ESC untuk batal.");
    inputNamaAkun("Nama akun: ", baru.nama);
    if (baru.nama[0] == '\0')
        return 1;
    if (cariAkun(data, baru.nama)) {
        pemberitahuanSalah("DAFTAR AKUN", "Nama akun sudah dipakai.");
        return 1;
    }

    mulaiLayar("DAFTAR AKUN USER");
    detail("Nama akun", baru.nama);
    barisTengah("Pakai kata sandi latihan, minimal 6 karakter yang memuat huruf dan angka.");
    barisTengah("ESC: batal dan kembali ke halaman depan.");
    inputPassword("Kata sandi: ", baru.sandi);
    if (baru.sandi[0] == '\0')
        return 1;

    mulaiLayar("DAFTAR AKUN USER");
    detail("Nama akun", baru.nama);
    barisTengah("ESC: batal dan kembali ke halaman depan.");
    char ulang[20];
    inputPassword("Ulangi kata sandi: ", ulang);
    if (ulang[0] == '\0')
        return 1;
    if (strcmp(baru.sandi, ulang) != 0) {
        pemberitahuanSalah("DAFTAR AKUN", "Kedua kata sandi berbeda. Ulangi pendaftaran.");
        return 1;
    }

    if (!simpanAkunBaru(&baru))
        return 0;
    data->akun[data->jumlahAkun++] = baru;
    pemberitahuan("DAFTAR AKUN", "Akun User tersimpan. Silakan pilih Login.");
    return 1;
}

int konfirmasiKeluar(const char *judul, const char *tindakan)
{
    const char *menu[] = {tindakan};
    mulaiLayar(judul);
    tampilMenu(menu, 1, "Batal (ESC)");
    if (pilihMenu(1, 1) == 1)
        return 1;
    return 0;
}

int menuSesi(Data *data, const Akun *akun)
{
    const char *menuAdmin[] = {"Daftar dan cari pengurus", "Kelola kegiatan", "Kelola penugasan", "Lihat rekap kegiatan"};
    const char *menuUser[] = {"Daftar dan cari pengurus", "Lihat daftar kegiatan", "Lihat rekap kegiatan"};
    int admin = akun->peran == 'A';
    while (1) {
        int pilihan;
        if (admin == 1) {
            mulaiLayar("SYNTAXCORP - ADMIN");
            detail("Akun", akun->nama);
            tampilMenu(menuAdmin, 4, "Keluar akun (ESC)");
            pilihan = pilihMenu(4, 1);
        } else {
            mulaiLayar("SYNTAXCORP - USER");
            detail("Akun", akun->nama);
            tampilMenu(menuUser, 3, "Keluar akun (ESC)");
            pilihan = pilihMenu(3, 1);
        }
        if (!pilihan) {
            if (konfirmasiKeluar("KONFIRMASI KELUAR AKUN", "Ya, keluar akun"))
                return 1;
            continue;
        }
        if (pilihan == 1)
            menuPengurus(data);
        else if (!admin && pilihan == 2)
            daftarKegiatan(data);
        else if (pilihan == 4 || (!admin && pilihan == 3))
            menuRekap(data);
        else if (admin && pilihan == 2) {
            if (!menuKegiatan(data))
                return 0;
        } else if (admin && pilihan == 3) {
            if (!menuPenugasan(data))
                return 0;
        }
    }
}

void tampilLogoAwal()
{
    barisTengah("+============================================================+");
    barisTengah("|   ____              _                ____                  |");
    barisTengah("|  / ___| _   _ _ __ | |_ __ ___  __  / ___|___  _ __ _ __   |");
    barisTengah("|  \\___ \\| | | | '_ \\| __/ _` \\ \\/ / | |   / _ \\| '__| '_ \\  |");
    barisTengah("|   ___) | |_| | | | | || (_| |>  <  | |__| (_) | |  | |_) | |");
    barisTengah("|  |____/ \\__, |_| |_|\\__\\__,_/_/\\_\\  \\____\\___/|_|  | .__/  |");
    barisTengah("|         |___/                                      |_|     |");
    barisTengah("+============================================================+");
}

int main()
{
    Data data = {0};
    if (!muatData(&data)) {
        bebaskanData(&data);
        return 1;
    }

    system("mode con cols=120 lines=32 >nul 2>&1");
    const char *menu[] = {"Login", "Daftar"};
    int berhasil = 1;
    while (berhasil) {
        mulaiLayar("SYNTAXCORP");
        tampilLogoAwal();
        tampilMenu(menu, 2, NULL);
        barisTengah("ESC: keluar aplikasi");
        int pilihan = pilihMenu(2, 0);
        if (!pilihan) {
            if (konfirmasiKeluar("KONFIRMASI KELUAR APLIKASI", "Ya, keluar aplikasi"))
                break;
            continue;
        }
        if (pilihan == 1) {
            const Akun *akun = login(&data);
            if (akun)
                berhasil = menuSesi(&data, akun);
        } else {
            berhasil = daftarAkun(&data);
        }
    }

    if (!berhasil)
        pemberitahuan("PENYIMPANAN GAGAL", "Sesi dihentikan. Periksa file data sebelum menjalankan program lagi.");
    else {
        system("cls");
        printf("Program selesai.\n");
    }
    bebaskanData(&data);
    if (berhasil == 0)
        return 1;
    return 0;
}
