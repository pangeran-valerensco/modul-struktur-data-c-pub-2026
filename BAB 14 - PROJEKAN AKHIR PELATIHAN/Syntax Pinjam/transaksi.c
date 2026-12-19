#include "pinjam.h"
#include "tampilan.h"
#include "validasi.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Bab 8: setiap permintaan baru masuk melalui tail.
int enqueue(Data *data, const char *kode, const char *pengguna)
{
    Pengajuan *baru = malloc(sizeof(Pengajuan));
    if (baru == NULL)
        return 0;
    strcpy(baru->kode, kode);
    strcpy(baru->pengguna, pengguna);
    baru->next = NULL;
    if (data->head == NULL)
        data->head = baru;
    else
        data->tail->next = baru;
    data->tail = baru;
    return 1;
}

void dequeue(Data *data)
{
    Pengajuan *depan = data->head;
    data->head = depan->next;
    if (data->head == NULL)
        data->tail = NULL;
    free(depan);
}

void kosongkanAntrean(Data *data)
{
    while (data->head != NULL)
        dequeue(data);
}

// Pengguna kosong berarti cari siapa saja yang mengajukan kode alat ini.
int posisiPengajuan(const Data *data, const char *kode, const char *pengguna)
{
    int posisi = 1;
    for (Pengajuan *p = data->head; p != NULL; p = p->next) {
        if (strcmp(p->kode, kode) == 0 &&
            (pengguna[0] == '\0' || strcmp(p->pengguna, pengguna) == 0))
            return posisi;
        posisi++;
    }
    return 0;
}

const char *hambatanPinjam(const Data *data, const Barang *barang, const char *pengguna)
{
    if (jumlahDipinjam(data, barang->kode, pengguna))
        return "User masih meminjam alat ini.";
    if (jumlahDipinjam(data, barang->kode, "") >= barang->total)
        return "Stok alat habis.";
    if (data->jumlahPinjaman >= 100)
        return "Kapasitas pinjaman aktif penuh.";
    return NULL;
}

int ajukanPeminjaman(Data *data, const char *pengguna)
{
    const char *pesan = NULL;
    while (1) {
        int i = pilihBarang(data, "AJUKAN PEMINJAMAN", pesan);
        if (i == -1)
            return 1;
        Barang *barang = &data->barang[i];
        if (posisiPengajuan(data, barang->kode, pengguna) != 0) {
            printf("\a");
            pesan = "Pengajuan alat ini masih menunggu. Pilih alat lain.";
            continue;
        }
        pesan = hambatanPinjam(data, barang, pengguna);
        if (pesan != NULL) {
            printf("\a");
            continue;
        }
        mulaiLayar("KONFIRMASI PENGAJUAN");
        detail("Peminjam", pengguna);
        detail("Kode", barang->kode);
        detail("Nama alat", barang->nama);
        detail("Jumlah", "1 unit");
        awalBaris();
        akhirBaris(printf("Tersedia: %d unit", barang->total - jumlahDipinjam(data, barang->kode, "")));
        if (konfirmasi("Kirim pengajuan") == 0) {
            pesan = "Pengajuan dibatalkan.";
            continue;
        }
        if (!enqueue(data, barang->kode, pengguna)) {
            pemberitahuanSalah("PENGAJUAN GAGAL", "Memori tidak cukup.");
            return 1;
        }
        if (!simpanPengajuan(data->tail))
            return 0;
        mulaiLayar("PENGAJUAN TERKIRIM");
        barisTengah("Pantau di Pengajuan saya. Setelah disetujui, alat muncul di Pinjaman saya.");
        awalBaris();
        int lebar = printf("Posisi antrean: %d", posisiPengajuan(data, barang->kode, pengguna));
        akhirBaris(lebar);
        tungguKembali();
        return 1;
    }
}

int prosesTerdepan(Data *data)
{
    Pengajuan *depan = data->head;
    int i = cariKodeBarang(data->barang, data->jumlahBarang, depan->kode);
    Barang *alat = &data->barang[i];
    const char *hambatan = hambatanPinjam(data, alat, depan->pengguna);
    const char *menu[] = {"Setujui", "Tolak"};
    while (1) {
        mulaiLayar("PENGAJUAN TERDEPAN");
        detail("Username", depan->pengguna);
        detail("Kode", depan->kode);
        detail("Nama alat", alat->nama);
        awalBaris();
        akhirBaris(printf("Tersedia: %d unit", alat->total - jumlahDipinjam(data, alat->kode, "")));
        if (hambatan != NULL) {
            barisTengah(hambatan);
            barisTengah("Pilih Tolak, atau tekan ESC agar pengajuan tetap menunggu.");
        }
        tampilMenu(menu, 2, "Kembali (ESC)");
        int pilihan = pilihMenu(2);
        if (pilihan == 0)
            return 1;
        if (pilihan == 1 && hambatan != NULL) {
            pemberitahuanSalah("BELUM BISA DISETUJUI", hambatan);
            continue;
        }
        mulaiLayar("KONFIRMASI KEPUTUSAN");
        detail("Peminjam", depan->pengguna);
        detail("Alat", alat->nama);
        int id = 1;
        if (pilihan == 1) {
            if (!konfirmasi("Serahkan satu unit"))
                continue;
            while (cariIdPinjam(data, id) != -1)
                id++;
            Pinjaman *pinjaman = &data->pinjaman[data->jumlahPinjaman];
            pinjaman->id = id;
            strcpy(pinjaman->pengguna, depan->pengguna);
            strcpy(pinjaman->kode, depan->kode);
            data->jumlahPinjaman++;
        } else if (!konfirmasi("Tolak pengajuan"))
            continue;

        dequeue(data);
        if (!simpanTransaksi(data, 1, pilihan == 1))
            return 0;
        if (pilihan == 1) {
            mulaiLayar("PENGAJUAN DISETUJUI");
            awalBaris();
            int lebar = printf("%s diserahkan. ID pinjam: %03d.", alat->nama, id);
            akhirBaris(lebar);
            tungguKembali();
        } else
            pemberitahuan("PENGAJUAN DITOLAK", "Pengajuan terdepan telah dikeluarkan.");
        return 1;
    }
}

int lihatPengajuan(Data *data, const char *pengguna)
{
    int halaman = 1;
    while (1) {
        if (pengguna[0] == '\0')
            mulaiLayar("PENGAJUAN PEMINJAMAN");
        else
            mulaiLayar("PENGAJUAN SAYA");
        awalBaris();
        akhirBaris(printf("Urutan | %-20s | Kode | %-50s | Tersedia", "Username", "Nama alat"));
        int urutan = 0, jumlah = 0;
        for (Pengajuan *p = data->head; p != NULL; p = p->next) {
            urutan++;
            if (pengguna[0] != '\0' && strcmp(p->pengguna, pengguna) != 0)
                continue;
            jumlah++;
            if (jumlah > (halaman - 1) * 10 && jumlah <= halaman * 10) {
                int i = cariKodeBarang(data->barang, data->jumlahBarang, p->kode);
                awalBaris();
                int lebar = printf("%6d | %-20s | %-4s | %-50s | %8d", urutan, p->pengguna,
                                   p->kode, data->barang[i].nama,
                                   data->barang[i].total - jumlahDipinjam(data, p->kode, ""));
                akhirBaris(lebar);
            }
        }
        if (jumlah == 0) {
            barisTengah("Belum ada pengajuan yang menunggu.");
            tungguKembali();
            return 1;
        }
        int total = (jumlah + 9) / 10;
        barisHalaman(halaman, total);
        barisTengah("Panah kiri/kanan: pindah halaman  |  0 atau ESC: kembali");
        if (pengguna[0] == '\0') {
            awalBaris();
            int lebar = printf("Enter: proses %s - %s (urutan pertama).",
                               data->head->pengguna, data->head->kode);
            akhirBaris(lebar);
        }
        akhirForm();
        while (1) {
            int tombol = bacaTombol();
            if (pengguna[0] == '\0' && tombol == 13) {
                if (!prosesTerdepan(data))
                    return 0;
                halaman = 1;
                break;
            }
            if (tombol == '0' || tombol == 27)
                return 1;
            if (tombol == 256 + 75 && halaman > 1) {
                halaman--;
                break;
            }
            if (tombol == 256 + 77 && halaman < total) {
                halaman++;
                break;
            }
            pesanSalah("Gunakan panah pada halaman yang tersedia, 0 atau ESC.");
        }
    }
}

int lihatPinjaman(Data *data, const char *pengguna)
{
    int admin = pengguna[0] == '\0';
    int halaman = 1;
    char id[4] = "";
    const char *pesan = NULL;
    while (1) {
        if (admin) {
            mulaiLayar("PINJAMAN AKTIF DAN PENGEMBALIAN");
            awalBaris();
            akhirBaris(printf("ID  | %-20s | %-34s | Kode | Nama alat", "Username", "Nama peminjam"));
        } else {
            mulaiLayar("PINJAMAN SAYA");
            barisTeks("ID  | Kode | Nama alat");
        }
        int jumlah = 0;
        for (int i = 0; i < data->jumlahPinjaman; i++) {
            const Pinjaman *p = &data->pinjaman[i];
            if (!admin && strcmp(p->pengguna, pengguna) != 0)
                continue;
            jumlah++;
            if (jumlah <= (halaman - 1) * 10 || jumlah > halaman * 10)
                continue;
            int alat = cariKodeBarang(data->barang, data->jumlahBarang, p->kode);
            awalBaris();
            if (admin) {
                int akun = cariAkun(data->akun, data->jumlahAkun, p->pengguna);
                akhirBaris(printf("%03d | %-20s | %-34.34s | %s | %.33s", p->id, p->pengguna,
                                  data->akun[akun].nama, p->kode, data->barang[alat].nama));
            } else
                akhirBaris(printf("%03d | %s | %s", p->id, p->kode, data->barang[alat].nama));
        }
        if (jumlah == 0) {
            barisTengah("Belum ada pinjaman aktif.");
            tungguKembali();
            return 1;
        }
        int total = (jumlah + 9) / 10;
        barisHalaman(halaman, total);
        barisTengah("Panah kiri/kanan: pindah halaman  |  ESC: kembali");
        if (!admin) {
            akhirForm();
            int tombol = bacaTombol();
            if (tombol == 27 || tombol == '0')
                return 1;
            if (tombol == 256 + 75 && halaman > 1)
                halaman--;
            else if (tombol == 256 + 77 && halaman < total)
                halaman++;
            else
                printf("\a");
            continue;
        }
        barisTengah("Masukkan ID pinjam untuk mencatat pengembalian satu unit.");
        int sebelumnya = halaman;
        inputIdPinjam(id, &halaman, total, pesan);
        pesan = NULL;
        if (sebelumnya != halaman)
            continue;
        if (id[0] == '\0')
            return 1;
        int nomor;
        bacaBilangan(id, &nomor);
        id[0] = '\0';
        int i = cariIdPinjam(data, nomor);
        if (i == -1) {
            pesan = "ID pinjam tidak ditemukan.";
            continue;
        }
        Pinjaman *p = &data->pinjaman[i];
        int alat = cariKodeBarang(data->barang, data->jumlahBarang, p->kode);
        int akun = cariAkun(data->akun, data->jumlahAkun, p->pengguna);
        mulaiLayar("KONFIRMASI PENGEMBALIAN");
        awalBaris();
        akhirBaris(printf("ID pinjam: %03d", p->id));
        detail("Username", p->pengguna);
        detail("Nama peminjam", data->akun[akun].nama);
        detail("Kode", p->kode);
        detail("Alat", data->barang[alat].nama);
        if (!konfirmasi("Catat pengembalian"))
            continue;
        // Geser isi array. Nomor pinjam yang lain tetap melekat pada peminjamnya.
        for (int j = i; j < data->jumlahPinjaman - 1; j++)
            data->pinjaman[j] = data->pinjaman[j + 1];
        data->jumlahPinjaman--;
        if (!simpanTransaksi(data, 0, 1))
            return 0;
        pemberitahuan("ALAT DIKEMBALIKAN", "Satu unit kembali tersedia.");
        if (halaman > 1 && (halaman - 1) * 10 >= jumlah - 1)
            halaman--;
    }
}
