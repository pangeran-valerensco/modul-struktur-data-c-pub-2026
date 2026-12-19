#include "layanan.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

// ========== OPERASI QUEUE ==========
int enqueue(Antrean *antrean, Peserta peserta) {
    Simpul *baru = malloc(sizeof(Simpul));
    if (baru == NULL)
        return 0;
    baru->peserta = peserta;
    baru->next = NULL;
    if (antrean->tail == NULL)
        antrean->head = baru;
    else
        antrean->tail->next = baru; // Sambungkan peserta baru setelah peserta terakhir
    antrean->tail = baru;
    antrean->jumlah++;
    return 1;
}

void dequeue(Antrean *antrean) {
    if (antrean->head == NULL)
        return;
    Simpul *lama = antrean->head;
    antrean->head = lama->next;
    // Setelah peserta terakhir keluar, kedua ujung antrean kosong.
    if (antrean->head == NULL)
        antrean->tail = NULL;
    free(lama);
    antrean->jumlah--;
}

// ========== SALIN, CARI, DAN URUTKAN PESERTA ==========
int salinAntrean(Antrean *antrean, Peserta daftar[]) {
    int jumlah = 0;
    Simpul *p = antrean->head;
    while (p != NULL) {
        daftar[jumlah] = p->peserta;
        jumlah++;
        p = p->next;
    }
    return jumlah;
}

int cariNama(Peserta daftar[], int jumlah, char nama[], Peserta hasil[]) {
    int ditemukan = 0;
    for (int i = 0; i < jumlah; i++) {
        for (int awal = 0; daftar[i].nama[awal] != '\0'; awal++) {
            int j = 0;
            while (nama[j] != '\0' && daftar[i].nama[awal + j] != '\0' &&
                   tolower((unsigned char)nama[j]) == tolower((unsigned char)daftar[i].nama[awal + j]))
                j++;
            if (nama[j] == '\0') {
                hasil[ditemukan++] = daftar[i]; // Simpan peserta yang namanya cocok
                break;
            }
        }
    }
    return ditemukan;
}

void urutNama(Peserta daftar[], int jumlah) {
    // Geser record lengkap pada salinan agar giliran asli tetap.
    for (int i = 1; i < jumlah; i++) {
        Peserta kunci = daftar[i];
        int j = i - 1;
        while (j >= 0 && strcmp(daftar[j].nama, kunci.nama) > 0) {
            daftar[j + 1] = daftar[j];
            j--;
        }
        daftar[j + 1] = kunci;
    }
}

// ========== TAMPILKAN DAFTAR PESERTA ==========
// pilih=1 mengembalikan nomor yang dipilih dari salinan daftar.
int tampilDaftar(Peserta daftar[], int jumlah, int pilih) {
    int halaman = 1, total = (jumlah + 9) / 10;
    // Simpan ketikan saat tabel digambar kembali di halaman lain.
    char nomor[7] = "";
    int idx = 0;
    while (1) {
        layar("DAFTAR PESERTA");
        printf("  *   Nomor | %-40s | Topik\n", "Nama");
        printf("  *   -------------------------------------------------------------------------------------------\n");
        for (int i = (halaman - 1) * 10; i < jumlah && i < halaman * 10; i++)
            printf("  *   %5d | %-40.40s | %.40s\n", daftar[i].nomor, daftar[i].nama, daftar[i].topik);
        if (jumlah == 0) {
            printf("\n  *   Daftar kosong. Tekan ESC atau 0 untuk kembali.\n");
            pilihMenu(0);
            return 0;
        }
        printf("\n  *   Halaman %d/%d | Panah kiri/kanan | ESC kembali\n", halaman, total);
        int x = 0, y = 0;
        if (pilih) {
            printf("  *   Nomor giliran: ");
            getxy(&x, &y);
            printf("%s", nomor);
        }
        while (1) {
            int tombol = getch();
            if (tombol == 27 || (!pilih && tombol == '0'))
                return 0;
            if (tombol == 0 || tombol == 224) {
                tombol = getch();
                if (tombol == 75 && halaman > 1) {
                    halaman--;
                    break;
                }
                if (tombol == 77 && halaman < total) {
                    halaman++;
                    break;
                }
            } else if (pilih && isdigit(tombol) && idx < 6) {
                if (idx == 0) {
                    gotoxy(6, y + 2);
                    printf("%34s", "");
                    gotoxy(x, y);
                }
                nomor[idx++] = tombol;
                nomor[idx] = '\0';
                printf("%c", tombol);
                continue;
            } else if (pilih && tombol == 8 && idx > 0) {
                nomor[--idx] = '\0';
                printf("\b \b");
                continue;
            } else if (pilih && tombol == 13 && idx > 0) {
                int nilai = 0;
                for (int i = 0; i < idx; i++)
                    nilai = nilai * 10 + nomor[i] - '0';
                for (int i = 0; i < jumlah; i++) {
                    if (daftar[i].nomor == nilai)
                        return nilai;
                }
                gotoxy(6, y + 2);
                printf("Nomor tidak ditemukan. Coba lagi.");
                gotoxy(x, y);
                printf("%6s", "");
                gotoxy(x, y);
                idx = 0;
                nomor[0] = '\0';
            }
            printf("\a");
        }
    }
}
