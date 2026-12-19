#include "validasi.h"
#include "tampilan.h"
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

int barisLayar;
int barisPesan;
int kolomInput;
int barisInput;

void setColor(int color)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void gotoxy(int x, int y)
{
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void batasLayar()
{
    printf("     ");
    for (int i = 0; i < 110; i++)
        printf("*");
    printf("\n");
    barisLayar++;
}

void awalBaris()
{
    printf("     * ");
}

void akhirBaris(int lebar)
{
    printf("%*s *\n", 106 - lebar, "");
    barisLayar++;
}

void barisTeks(const char *teks)
{
    awalBaris();
    printf("%-106.106s", teks);
    akhirBaris(106);
}

void barisTengah(const char *teks)
{
    int panjang = (int)strlen(teks);
    int kiri = (106 - panjang) / 2;
    awalBaris();
    printf("%*s%s", kiri, "", teks);
    akhirBaris(kiri + panjang);
}

void mulaiLayar(const char *judul)
{
    system("cls");
    barisLayar = 0;
    batasLayar();
    barisTeks("");
    barisTeks("");
    barisTengah(judul);
    barisTeks("");
}

void tampilMenu(const char *pilihan[], int jumlah, const char *kembali)
{
    int terpanjang = 0;
    for (int i = 0; i < jumlah; i++) {
        int panjang = (int)strlen(pilihan[i]);
        if (panjang > terpanjang)
            terpanjang = panjang;
    }
    if (kembali && (int)strlen(kembali) > terpanjang)
        terpanjang = (int)strlen(kembali);
    int kiri = (106 - terpanjang - 3) / 2;

    for (int i = 0; i < 2; i++)
        barisTeks("");
    for (int i = 0; i < jumlah; i++) {
        awalBaris();
        printf("%*s%d. %s", kiri, "", i + 1, pilihan[i]);
        akhirBaris(kiri + 3 + (int)strlen(pilihan[i]));
    }
    if (kembali) {
        awalBaris();
        printf("%*s0. %s", kiri, "", kembali);
        akhirBaris(kiri + 3 + (int)strlen(kembali));
    }
}

void siapkanMasukan(const char *label, int lebar)
{
    barisTeks("");
    barisPesan = barisLayar;
    barisTeks("");
    barisInput = barisLayar;
    int panjang = (int)strlen(label);
    int kiri = (106 - panjang - lebar - 4) / 2;

    awalBaris();
    printf("%*s%s[ %*s ]", kiri, "", label, lebar, "");
    akhirBaris(kiri + panjang + lebar + 4);
    barisTeks("");
    batasLayar();
    kolomInput = 7 + kiri + panjang + 2;
    gotoxy(kolomInput, barisInput);
}

void pesanSalah(const char *pesan, int panjang)
{
    printf("\a");
    gotoxy(7, barisPesan);
    setColor(12);
    printf("%-106.106s", pesan);
    setColor(7);
    gotoxy(kolomInput + panjang, barisInput);
}

int bacaTombol()
{
    int tombol = getch();
    if (tombol == 0 || tombol == 224)
        return 256 + getch();
    return tombol;
}

int pilihMenu(int maksimum, int adaNol)
{
    siapkanMasukan("Pilihan: ", 1);
    while (1) {
        int tombol = bacaTombol();
        if (tombol == 27 || (adaNol && tombol == '0'))
            return 0;
        if (tombol >= '1' && tombol <= '0' + maksimum)
            return tombol - '0';
        if (tombol != 13)
            pesanSalah("Tekan nomor yang tertera pada menu.", 0);
    }
}

void barisHalaman(int halaman, int total)
{
    int lebar = 11;
    if (halaman >= 10)
        lebar++;
    if (total >= 10)
        lebar++;
    if (halaman >= 100)
        lebar++;
    if (total >= 100)
        lebar++;
    int kiri = (106 - lebar) / 2;
    awalBaris();
    printf("%*sHalaman %d/%d", kiri, "", halaman, total);
    akhirBaris(kiri + lebar);
}

int navigasiHalaman(int halaman, int total, int bolehPilih)
{
    barisTeks("");
    barisHalaman(halaman, total);
    if (total > 1)
        barisTengah("Panah kiri: sebelumnya  |  Panah kanan: berikutnya");
    if (bolehPilih == 1)
        barisTengah("Enter: masukkan ID  |  0 atau ESC: kembali");
    else
        barisTengah("0 atau ESC: kembali");
    siapkanMasukan("Navigasi: ", 1);
    while (1) {
        int tombol = bacaTombol();
        if (tombol == 27 || tombol == '0')
            return 0;
        if (bolehPilih && tombol == 13)
            return -1;
        if (tombol == 256 + 75 && halaman > 1)
            return halaman - 1;
        if (tombol == 256 + 77 && halaman < total)
            return halaman + 1;
        if (tombol != 13)
            pesanSalah("Gunakan tombol yang tersedia pada halaman ini.", 0);
    }
}

int pilihHalaman(int halaman, int total)
{
    return navigasiHalaman(halaman, total, 0);
}

int pilihDaftar(int halaman, int total)
{
    return navigasiHalaman(halaman, total, 1);
}

void tungguKembali()
{
    barisTengah("Enter, 0 atau ESC: kembali");
    siapkanMasukan("Kembali: ", 1);
    while (1) {
        int tombol = bacaTombol();
        if (tombol == 27 || tombol == '0' || tombol == 13)
            return;
        pesanSalah("Tekan Enter, 0 atau ESC untuk kembali.", 0);
    }
}

void pemberitahuan(const char *judul, const char *pesan)
{
    mulaiLayar(judul);
    barisTeks("");
    barisTengah(pesan);
    barisTeks("");
    tungguKembali();
}

void pemberitahuanSalah(const char *judul, const char *pesan)
{
    mulaiLayar(judul);
    printf("\a");
    setColor(12);
    barisTengah(pesan);
    setColor(7);
    tungguKembali();
}


void inputAngka(const char *label, char buffer[], int maxPanjang, int minimum, int maksimum)
{
    int idx = 0;
    siapkanMasukan(label, maxPanjang - 1);
    while (1) {
        int tombol = bacaTombol();

        if (tombol >= '0' && tombol <= '9') {
            if (idx < maxPanjang - 1) {
                buffer[idx++] = tombol;
                printf("%c", tombol);
            } else {
                pesanSalah("Isian sudah mencapai panjang maksimum.", idx);
            }
        } else if (tombol == 8 && idx > 0) {
            idx--;
            printf("\b \b");
        } else if (tombol == 13 && idx > 0) {
            int nilai;
            buffer[idx] = '\0';
            if (bacaBilangan(buffer, &nilai) && nilai >= minimum && nilai <= maksimum)
                break;
            pesanSalah("Angka di luar batas pilihan. Perbaiki isian.", idx);
        } else if (tombol == 27) {
            buffer[0] = '\0';
            break;
        } else if (tombol == 13) {
            pesanSalah("Isian masih kosong.", idx);
        } else {
            pesanSalah("Masukkan angka 0 sampai 9.", idx);
        }
    }
}

int bacaNomor(const char *label, int minimum, int maksimum)
{
    char buffer[11];
    int nilai = 0;
    inputAngka(label, buffer, sizeof buffer, minimum, maksimum);
    if (buffer[0] != '\0')
        bacaBilangan(buffer, &nilai);
    return nilai;
}

void inputKarakter(const char *label, char buffer[], int maxPanjang, int untukAkun)
{
    int idx = 0;
    siapkanMasukan(label, maxPanjang - 1);
    while (1) {
        int tombol = bacaTombol();
        int karakterValid = 0;
        if (tombol >= 32 && tombol <= 255 && tombol != 127 && tombol != '/') {
            if (untukAkun == 0 || karakterNamaAkun(tombol))
                karakterValid = 1;
        }

        if (karakterValid == 1) {
            if (idx < maxPanjang - 1) {
                buffer[idx++] = tombol;
                printf("%c", tombol);
            } else {
                pesanSalah("Isian sudah mencapai panjang maksimum.", idx);
            }
        } else if (tombol == 8 && idx > 0) {
            idx--;
            printf("\b \b");
        } else if (tombol == 13 && idx > 0) {
            buffer[idx] = '\0';
            pangkasSpasi(buffer);
            if (buffer[0] != '\0')
                break;
            while (idx > 0) {
                idx--;
                printf("\b \b");
            }
            pesanSalah("Isian harus memuat selain spasi.", 0);
        } else if (tombol == 27) {
            buffer[0] = '\0';
            break;
        } else if (tombol == 13) {
            pesanSalah("Isian masih kosong.", idx);
        } else {
            pesanSalah("Tombol tidak sesuai untuk isian ini.", idx);
        }
    }
}

void inputTeks(const char *label, char buffer[], int kapasitas)
{
    inputKarakter(label, buffer, kapasitas, 0);
}

void inputNamaAkun(const char *label, char buffer[])
{
    inputKarakter(label, buffer, 21, 1);
}

void inputTanggal(const char *label, char buffer[])
{
    int idx = 0;
    siapkanMasukan(label, 10);
    while (1) {
        int tombol = bacaTombol();
        int karakterValid = 0;
        if (idx == 4 || idx == 7) {
            if (tombol == '-')
                karakterValid = 1;
        } else if (tombol >= '0' && tombol <= '9') {
            karakterValid = 1;
        }

        if (karakterValid == 1 && idx < 10) {
            buffer[idx++] = tombol;
            printf("%c", tombol);
        } else if (tombol == 8 && idx > 0) {
            idx--;
            printf("\b \b");
        } else if (tombol == 13 && idx > 0) {
            buffer[idx] = '\0';
            if (tanggalValid(buffer))
                break;
            pesanSalah("Tanggal tidak sah. Gunakan format YYYY-MM-DD.", idx);
        } else if (tombol == 27) {
            buffer[0] = '\0';
            break;
        } else {
            pesanSalah("Masukkan tanggal dengan format YYYY-MM-DD.", idx);
        }
    }
}

void inputPassword(const char *label, char buffer[])
{
    int idx = 0;
    siapkanMasukan(label, 19);
    while (1) {
        int tombol = bacaTombol();
        if (tombol <= 255 && karakterSandi(tombol)) {
            if (idx < 19) {
                buffer[idx++] = tombol;
                printf("*");
            } else {
                pesanSalah("Isian sudah mencapai panjang maksimum.", idx);
            }
        } else if (tombol == 8 && idx > 0) {
            idx--;
            printf("\b \b");
        } else if (tombol == 13 && idx > 0) {
            buffer[idx] = '\0';
            if (sandiValid(buffer))
                break;
            pesanSalah("Gunakan minimal 6 karakter yang memuat huruf dan angka.", idx);
        } else if (tombol == 27) {
            buffer[0] = '\0';
            break;
        } else if (tombol == 13) {
            pesanSalah("Isian masih kosong.", idx);
        } else {
            pesanSalah("Tombol tidak sesuai untuk kata sandi.", idx);
        }
    }
}
