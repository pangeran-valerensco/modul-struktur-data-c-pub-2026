#include "layanan.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ========== PENDAFTARAN KONSULTASI ==========
void daftarKonsultasi(Antrean *antrean) {
    layar("DAFTAR KONSULTASI");
    if (antrean->jumlah >= 100 ||
        (antrean->tail != NULL && antrean->tail->peserta.nomor == 999999)) {
        printf("  *   Kapasitas atau nomor giliran mencapai batas.\n");
        pilihMenu(0);
        return;
    }
    Peserta baru = {0};
    baru.nomor = 1;
    if (antrean->tail != NULL)
        baru.nomor = antrean->tail->peserta.nomor + 1;
    printf("  *   Nama (huruf dan spasi): ");
    inputTeks(baru.nama, 41, 'N');
    if (baru.nama[0] == '\0')
        return;
    printf("\n  *   Topik: ");
    inputTeks(baru.topik, 41, 'T');
    if (baru.topik[0] == '\0')
        return;
    printf("\n\n  *   Nomor %d | %s | %s\n  *   1. Konfirmasi pendaftaran\n", baru.nomor, baru.nama, baru.topik);
    if (pilihMenu(1)) {
        if (enqueue(antrean, baru))
            printf("\n  *   Terdaftar. Nomor giliran %d.\n", baru.nomor);
        else
            printf("\n  *   Memori tidak cukup. Pendaftaran gagal.\n");
        pilihMenu(0);
    }
}

// ========== PENYELESAIAN LAYANAN ==========
void selesaikanLayanan(Antrean *antrean) {
    layar("SELESAIKAN LAYANAN");
    if (antrean->head == NULL) {
        printf("  *   Antrean kosong.\n");
        pilihMenu(0);
        return;
    }
    Peserta p = antrean->head->peserta;
    printf("  *   Nomor %d | %s\n  *   Topik: %s\n", p.nomor, p.nama, p.topik);
    printf("  *   1. Konfirmasi konsultasi telah selesai\n");
    if (pilihMenu(1)) {
        dequeue(antrean); // Keluarkan peserta yang selesai dilayani
        printf("\n  *   Layanan selesai. Peserta terdepan dikeluarkan.\n");
        pilihMenu(0);
    }
}

// ========== PERUBAHAN DATA PESERTA ==========
void ubahPeserta(Antrean *antrean) {
    Peserta daftar[100];
    int jumlah = salinAntrean(antrean, daftar);
    int nomor = tampilDaftar(daftar, jumlah, 1);
    if (nomor == 0)
        return;
    Simpul *p = antrean->head;
    while (p->peserta.nomor != nomor)
        p = p->next;
    layar("UBAH DATA PESERTA");
    printf("  *   Nomor %d | %s | %s\n", nomor, p->peserta.nama, p->peserta.topik);
    printf("  *   1. Ubah nama\n");
    printf("  *   2. Ubah topik\n");
    int pilihan = pilihMenu(2);
    if (pilihan == 0)
        return;
    char baru[41] = "", jenis = 'T';
    // Tunjuk kolom yang dipilih petugas untuk diubah.
    char *lama = p->peserta.topik;
    if (pilihan == 1) {
        jenis = 'N';
        lama = p->peserta.nama;
    }
    printf("\n  *   Nilai baru: ");
    inputTeks(baru, 41, jenis);
    if (baru[0] == '\0')
        return;
    printf("\n\n  *   Lama: %s\n  *   Baru: %s\n  *   1. Konfirmasi perubahan\n", lama, baru);
    if (pilihMenu(1)) {
        // Ubah isi simpul yang sama agar giliran dan sambungannya tetap.
        strcpy(lama, baru); // Salin nilai baru ke kolom pilihan
        jumlah = salinAntrean(antrean, daftar);
        tampilDaftar(daftar, jumlah, 0);
    }
}

// ========== FUNCTION LOGIN ==========
int login() {
    char akun[21], sandi[21];
    FILE *file = fopen("data/petugas.txt", "r");
    if (file == NULL) {
        layar("LOGIN GAGAL");
        printf("  *   File data/petugas.txt tidak dapat dibuka.\n");
        pilihMenu(0);
        return -1;
    }
    // Membaca pasangan akun pertama dari file.
    int hasil = fscanf(file, "%20[^/\r\n]/%20[^/\r\n]", akun, sandi);
    int gagal = 0;
    if (hasil != 2)
        gagal = 1;
    // Bedakan akhir file yang normal dari pembacaan yang terputus.
    if (ferror(file))
        gagal = 1;
    int tutup = fclose(file);
    if (gagal || tutup != 0) {
        layar("LOGIN GAGAL");
        printf("  *   Periksa format username/sandi pada petugas.txt.\n");
        pilihMenu(0);
        return -1;
    }
    char pesan[60] = "";
    while (1) {
        layar("SELAMAT DATANG");
        // Logo ASCII diperoleh dari https://www.asciiart.eu/.
        printf("  *                   ____              _                  _          _\n");
        printf("  *                  / ___| _   _ _ __ | |_ __ ___  __    / \\   _ __ | |_ _ __ ___\n");
        printf("  *                  \\___ \\| | | | '_ \\| __/ _` \\ \\/ /   / _ \\ | '_ \\| __| '__/ _ \\\n");
        printf("  *                   ___) | |_| | | | | || (_| |>  <   / ___ \\| | | | |_| | |  __/\n");
        printf("  *                  |____/ \\__, |_| |_|\\__\\__,_/_/\\_\\ /_/   \\_\\_| |_|\\__|_|  \\___|\n");
        printf("  *                         |___/\n");
        gotoxy(36, 13);
        printf("Antrean Konsultasi Praktikum PUB");
        gotoxy(44, 16);
        printf("1. Masuk Petugas");
        gotoxy(44, 18);
        printf("0. Keluar aplikasi");
        gotoxy(28, 21);
        printf("%s", pesan);
        if (pilihMenu(1) == 0) {
            layar("KONFIRMASI KELUAR");
            printf("  *   Keluar aplikasi?\n");
            printf("  *   1. Ya, keluar\n");
            if (pilihMenu(1))
                return 0;
            continue;
        }
        pesan[0] = '\0';
        for (int coba = 1; coba <= 3; coba++) {
            char pengguna[21] = "", masukan[21] = "";
            layar("LOGIN PETUGAS");
            gotoxy(28, 5);
            printf("Percobaan %d/3 | ESC kembali ke halaman depan", coba);
            gotoxy(38, 8);
            printf("Username: ");
            inputTeks(pengguna, 21, 'U');
            if (pengguna[0] == '\0')
                break;
            gotoxy(41, 11);
            printf("Sandi: ");
            inputTeks(masukan, 21, 'P');
            if (masukan[0] == '\0')
                break;
            // Periksa pasangan akun setelah kedua isian selesai.
            if (strcmp(pengguna, akun) == 0 && strcmp(masukan, sandi) == 0)
                return 1;
            gotoxy(40, 15);
            printf("\aUsername atau sandi salah.");
            pilihMenu(0);
            if (coba == 3)
                strcpy(pesan, "Login gagal tiga kali. Silakan mulai lagi.");
        }
    }
}

// ========== PROGRAM UTAMA ==========
int main() {
    int akses = login(); // Periksa akses petugas sebelum memuat antrean
    if (akses == 0)
        return 0;
    if (akses == -1)
        return 1;
    layar("MEMUAT ANTREAN");
    Antrean antrean = {0};
    int keluar = 0, status = 0;
    if (!muatAntrean(&antrean)) {
        pilihMenu(0);
        keluar = 1;
        status = 1;
    }
    while (!keluar) {
        layar("MENU PETUGAS");
        printf("  *                     Antrean konsultasi praktikum PUB | %d peserta menunggu\n", antrean.jumlah);
        gotoxy(0, 8);
        printf("  *                              1. Daftarkan konsultasi\n");
        printf("  *                              2. Lihat antrean\n");
        printf("  *                              3. Selesaikan layanan\n");
        printf("  *                              4. Cari / urut nama\n");
        printf("  *                              5. Ubah data peserta\n");
        printf("  *                              0. Simpan dan kembali ke halaman depan\n");
        gotoxy(34, 19);
        printf("Simpan sebelum kembali ke halaman depan.");
        int pilihan = pilihMenu(5);
        Peserta daftar[100], hasil[100];
        int jumlah = salinAntrean(&antrean, daftar);
        switch (pilihan) {
            case 1: daftarKonsultasi(&antrean); break;
            case 2: tampilDaftar(daftar, jumlah, 0); break;
            case 3: selesaikanLayanan(&antrean); break;
            case 5: ubahPeserta(&antrean); break;
            case 4:
                layar("CARI / URUT NAMA");
                printf("\n  *   1. Cari potongan nama\n");
                printf("  *   2. Tampilkan nama A-Z\n");
                pilihan = pilihMenu(2);
                if (pilihan == 2) {
                    urutNama(daftar, jumlah); // Urutkan salinan untuk ditampilkan
                    tampilDaftar(daftar, jumlah, 0);
                }
                if (pilihan == 1) {
                    while (1) {
                        char nama[41] = "";
                        layar("CARI POTONGAN NAMA");
                        printf("  *   Nama: ");
                        inputTeks(nama, 41, 'T');
                        if (nama[0] == '\0')
                            break;
                        int cocok = cariNama(daftar, jumlah, nama, hasil);
                        tampilDaftar(hasil, cocok, 0);
                    }
                }
                break;
            case 0:
                layar("KEMBALI KE HALAMAN DEPAN");
                printf("\n  *   Simpan antrean dan kembali ke halaman depan?\n");
                printf("  *   1. Ya\n");
                if (pilihMenu(1)) {
                    int simpan = simpanAntrean(&antrean);
                    if (simpan == 1) {
                        akses = login();
                        if (akses == 0) {
                            keluar = 1;
                        } else if (akses == -1) {
                            keluar = 1;
                            status = 1;
                        }
                    } else {
                        printf("\n  *   Penyimpanan gagal.\n");
                        pilihMenu(0);
                    }
                }
                break;
        }
    }
    while (antrean.head != NULL)
        dequeue(&antrean);
    return status;
}
