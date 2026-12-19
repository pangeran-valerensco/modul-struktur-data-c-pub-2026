#include "validasi.h"
#include "tampilan.h"
#include <ctype.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

int kolomPesan, barisPesan, adaPesan;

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

void getxy(int *x, int *y)
{
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    *x = csbi.dwCursorPosition.X;
    *y = csbi.dwCursorPosition.Y;
}

void batasLayar()
{
    printf("     ");
    for (int i = 0; i < 110; i++)
        printf("*");
    printf("\n");
}

void awalBaris()
{
    printf("     * ");
}

void akhirBaris(int lebar)
{
    printf("%*s *\n", 106 - lebar, "");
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
    adaPesan = 0;
    batasLayar();
    barisTeks("");
    barisTeks("");
    barisTengah(judul);
    barisTeks("");
}

// Simpan posisi tepat setelah tanda kurung pembuka, sebelum bingkai selesai.
void kotakInput(const char *label, int lebar, int lebarForm, int *x, int *y)
{
    // Semua kotak dalam satu formulir mengikuti lebar isian terpanjang.
    int panjang = strlen(label) + lebar + 4;
    int kiri = (106 - (int)strlen(label) - lebarForm - 4) / 2;
    awalBaris();
    printf("%*s%s[ ", kiri, "", label);
    getxy(x, y);
    printf("%*s ]", lebar, "");
    akhirBaris(kiri + panjang);
}

void akhirForm()
{
    barisTeks("");
    awalBaris();
    getxy(&kolomPesan, &barisPesan);
    akhirBaris(0);
    barisTeks("");
    batasLayar();
}

void siapkanMasukan(const char *label, int lebar)
{
    int x, y;
    barisTeks("");
    kotakInput(label, lebar, lebar, &x, &y);
    akhirForm();
    gotoxy(x, y);
}

void tampilMenu(const char *pilihan[], int jumlah, const char *kembali)
{
    int terpanjang = strlen(kembali);
    for (int i = 0; i < jumlah; i++) {
        if ((int)strlen(pilihan[i]) > terpanjang)
            terpanjang = strlen(pilihan[i]);
    }
    int kiri = (106 - terpanjang - 3) / 2;
    barisTeks("");
    for (int i = 0; i < jumlah; i++) {
        awalBaris();
        printf("%*s%d. %s", kiri, "", i + 1, pilihan[i]);
        akhirBaris(kiri + 3 + (int)strlen(pilihan[i]));
    }
    awalBaris();
    printf("%*s0. %s", kiri, "", kembali);
    akhirBaris(kiri + 3 + (int)strlen(kembali));
    siapkanMasukan("Pilihan: ", 1);
}

void pesanSalah(const char *pesan)
{
    int x, y;
    getxy(&x, &y);
    gotoxy(kolomPesan, barisPesan);
    int kiri = (106 - (int)strlen(pesan)) / 2;
    setColor(12);
    printf("\a%*s%s", kiri, "", pesan);
    setColor(7);
    gotoxy(x, y);
    adaPesan = 1;
}

int bacaTombol()
{
    int tombol = getch();
    if (tombol == 0 || tombol == 224)
        tombol = 256 + getch();  // Bedakan kode panah dari huruf biasa.

    // Hapus pesan tanpa membuang tombol koreksi yang baru ditekan.
    if (adaPesan) {
        int x, y;
        getxy(&x, &y);
        gotoxy(kolomPesan, barisPesan);
        printf("%106s", "");
        gotoxy(x, y);
        adaPesan = 0;
    }
    return tombol;
}

int pilihMenu(int maksimum)
{
    while (1) {
        int tombol = bacaTombol();
        if (tombol == 27)
            return 0;
        if (tombol >= '0' && tombol <= '0' + maksimum)
            return tombol - '0';
        pesanSalah("Tekan nomor yang tertera pada menu.");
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

void tungguKembali()
{
    barisTengah("Enter, 0 atau ESC: kembali");
    siapkanMasukan("Kembali: ", 1);
    while (1) {
        int tombol = bacaTombol();
        if (tombol == 27 || tombol == '0' || tombol == 13)
            return;
        pesanSalah("Tekan Enter, 0 atau ESC untuk kembali.");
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

void inputJumlah(const char *label, int *jumlah)
{
    char buffer[4];
    int idx = 0;
    siapkanMasukan(label, 3);
    while (1) {
        int tombol = bacaTombol();
        if (tombol >= '0' && tombol <= '9') {
            if (idx < 3) {
                buffer[idx++] = tombol;
                printf("%c", tombol);
            } else {
                pesanSalah("Jumlah maksimal 3 digit.");
            }
        } else if (tombol == 8 && idx > 0) {
            idx--;
            printf("\b \b");
        } else if (tombol == 13) {
            buffer[idx] = '\0';
            if (bacaBilangan(buffer, jumlah) && *jumlah >= 1)
                return;
            pesanSalah("Masukkan jumlah 1 sampai 999 unit.");
        } else if (tombol == 27) {
            *jumlah = 0;
            return;
        } else {
            pesanSalah("Masukkan angka 0 sampai 9.");
        }
    }
}

void inputKarakter(char buffer[], int kapasitas, char jenis, int *halaman, int totalHalaman)
{
    int idx = 0;
    // Lanjutkan teks saat berpindah halaman atau memperbaiki username pendek.
    if (halaman != NULL || jenis == 'U') {
        idx = (int)strlen(buffer);
        printf("%s", buffer);
    }
    while (1) {
        int tombol = bacaTombol();
        int karakterValid = 0;
        if (tombol >= 32 && tombol <= 255 && tombol != 127 && tombol != '/') {
            if (jenis == 'K' || jenis == 'C') {
                // Tanda * hanya untuk mengembalikan semua hasil pencarian.
                if (idx == 0) {
                    tombol = toupper(tombol);
                    karakterValid = tombol == 'K' || (jenis == 'C' && tombol == '*');
                } else {
                    karakterValid = buffer[0] == 'K' && isdigit(tombol);
                }
            } else if (jenis == 'I')
                karakterValid = isdigit(tombol);
            else if (jenis == 'N')
                karakterValid = isalpha(tombol) || tombol == ' ';
            else if (jenis == 'U')
                karakterValid = karakterNamaAkun(tombol);
            else
                karakterValid = 1;
        }

        if (karakterValid == 1) {
            if (tombol == ' ' && (idx == 0 || buffer[idx - 1] == ' ')) {
                pesanSalah("Gunakan satu spasi di antara kata.");
            } else if (idx < kapasitas - 1) {
                buffer[idx++] = tombol;
                printf("%c", tombol);
            } else {
                pesanSalah("Isian sudah mencapai panjang maksimum.");
            }
        } else if (tombol == 8 && idx > 0) {
            idx--;
            printf("\b \b");
        } else if (tombol == 13 && idx > 0) {
            buffer[idx] = '\0';
            if ((jenis == 'K' || jenis == 'C') && buffer[0] != '*' && idx != 4)
                pesanSalah("Lengkapi kode dengan tiga digit, misalnya K001.");
            else if (buffer[idx - 1] == ' ')
                pesanSalah("Hapus spasi di akhir isian.");
            else
                break;
        } else if (halaman != NULL && (tombol == 256 + 75 || tombol == 256 + 77)) {
            int tujuan = *halaman;
            if (tombol == 256 + 75)
                tujuan--;
            else
                tujuan++;
            if (tujuan >= 1 && tujuan <= totalHalaman) {
                buffer[idx] = '\0';
                *halaman = tujuan;
                break;
            }
            pesanSalah("Sudah di batas halaman.");
        } else if (tombol == 27) {
            buffer[0] = '\0';
            break;
        } else if (tombol == 13) {
            pesanSalah("Isian masih kosong.");
        } else if (jenis == 'K' || jenis == 'C') {
            pesanSalah("Gunakan huruf K diikuti tiga digit, misalnya K001.");
        } else if (jenis == 'N') {
            pesanSalah("Nama hanya boleh berisi huruf dan spasi.");
        } else if (jenis == 'U') {
            pesanSalah("Username hanya boleh berisi huruf, angka dan garis bawah.");
        } else {
            pesanSalah("Tombol tidak sesuai untuk isian ini.");
        }
    }
}

void inputTeks(char buffer[], int kapasitas)
{
    inputKarakter(buffer, kapasitas, 'T', NULL, 0);
}

void inputKode(char kode[], int *halaman, int totalHalaman, const char *kesalahan)
{
    siapkanMasukan("Kode alat: ", 4);
    if (kesalahan != NULL)
        pesanSalah(kesalahan);
    inputKarakter(kode, 5, 'K', halaman, totalHalaman);
}

void inputPencarian(char masukan[], int pilihan, int *halaman, int totalHalaman)
{
    if (pilihan == 2) {
        siapkanMasukan("Cari kode: ", 4);
        inputKarakter(masukan, 5, 'C', halaman, totalHalaman);
    } else {
        siapkanMasukan("Cari nama: ", 50);
        inputKarakter(masukan, 51, 'T', halaman, totalHalaman);
    }
}

void inputNamaLengkap(char buffer[])
{
    inputKarakter(buffer, 51, 'N', NULL, 0);
}

void inputNamaAkun(char buffer[])
{
    inputKarakter(buffer, 21, 'U', NULL, 0);
}

void inputPassword(char buffer[], int cekSyarat)
{
    int idx = 0;
    while (1) {
        int tombol = bacaTombol();
        if (tombol <= 255 && karakterSandi(tombol)) {
            if (idx < 19) {
                buffer[idx++] = tombol;
                printf("*");
            } else {
                pesanSalah("Isian sudah mencapai panjang maksimum.");
            }
        } else if (tombol == 8 && idx > 0) {
            idx--;
            printf("\b \b");
        } else if (tombol == 13 && idx > 0) {
            buffer[idx] = '\0';
            if (cekSyarat == 0 || sandiValid(buffer))
                break;
            pesanSalah("Gunakan minimal 6 karakter yang memuat huruf dan angka.");
        } else if (tombol == 27) {
            buffer[0] = '\0';
            break;
        } else if (tombol == 13) {
            pesanSalah("Isian masih kosong.");
        } else {
            pesanSalah("Tombol tidak sesuai untuk kata sandi.");
        }
    }
}

void inputIdPinjam(char id[], int *halaman, int total, const char *pesan)
{
    siapkanMasukan("ID pinjam: ", 3);
    if (pesan != NULL)
        pesanSalah(pesan);
    inputKarakter(id, 4, 'I', halaman, total);
}
