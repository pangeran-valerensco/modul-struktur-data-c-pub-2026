#include "layanan.h"
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>

// ========== POSISI KURSOR ==========
void gotoxy(int x, int y) {
    COORD posisi;
    posisi.X = x;
    posisi.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), posisi);
}

void getxy(int *x, int *y) {
    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
    *x = info.dwCursorPosition.X;
    *y = info.dwCursorPosition.Y;
}

// ========== FUNCTION INPUT MENU ==========
int pilihMenu(int maksimum) {
    if (maksimum == 0) {
        int x, y;
        getxy(&x, &y);
        if (y > 22)
            y = 22;
        gotoxy(34, y + 2);
        printf("Enter, 0 atau ESC untuk melanjutkan");
    } else {
        gotoxy(39, 24);
        printf("Pilihan (0 / ESC kembali): ");
    }
    while (1) {
        int tombol = getch();
        if (tombol == 0 || tombol == 224) {
            getch();
            printf("\a");
        } else if (tombol == 27 || (maksimum == 0 && tombol == 13))
            return 0;
        else if (tombol >= '0' && tombol <= '0' + maksimum)
            return tombol - '0';
        else
            printf("\a");
    }
}

// ========== FUNCTION INPUT TEKS ==========
// N nama, T topik, U username, P sandi bertanda bintang.
void inputTeks(char teks[], int kapasitas, char jenis) {
    int x, y, idx = 0;
    getxy(&x, &y);
    // Semua isian memakai satu baris petunjuk agar tidak meninggalkan jejak.
    gotoxy(6, 22);
    printf("%-96s", "");
    gotoxy(6, 22);
    printf("Maksimal %d karakter | Enter selesai | ESC batal", kapasitas - 1);
    gotoxy(x, y);
    while (1) {
        int tombol = getch();
        if (tombol == 0 || tombol == 224) {
            getch();
        } else if (tombol == 27) {
            teks[0] = '\0';
            return;
        } else if (tombol == 8 && idx > 0) {
            idx--;
            printf("\b \b");
            continue;
        } else if (tombol == 13 && idx > 0 && teks[idx - 1] != ' ') {
            teks[idx] = '\0';
            return;
        } else if (tombol >= 32 && tombol <= 126 && tombol != '/') {
            int sah = 1;
            if (jenis == 'N')
                sah = isalpha(tombol) || tombol == ' ';
            if (jenis == 'U')
                sah = isalnum(tombol) || tombol == '_';
            if (jenis == 'P')
                sah = tombol != ' ';
            if (tombol == ' ' && (idx == 0 || teks[idx - 1] == ' '))
                sah = 0;
            if (sah && idx < kapasitas - 1) {
                teks[idx++] = tombol; // Simpan karakter yang lolos validasi
                if (jenis == 'P')
                    printf("*");
                else
                    printf("%c", tombol);
                continue;
            }
        }
        printf("\a");
    }
}

// ========== TAMPILAN HALAMAN ==========
// Bingkai dipakai bersama agar setiap menu memakai letak yang sama.
void layar(char judul[]) {
    system("cls");
    for (int x = 2; x <= 105; x++) {
        gotoxy(x, 1);
        printf("*");
        gotoxy(x, 29);
        printf("*");
    }
    for (int y = 2; y < 29; y++) {
        gotoxy(2, y);
        printf("*");
        gotoxy(105, y);
        printf("*");
    }
    gotoxy((108 - (int)strlen(judul)) / 2, 3);
    printf("%s", judul);
    gotoxy(26, 28);
    printf("SYNTAX ANTRE  *  Konsultasi Praktikum PUB  *  ESC kembali");
    gotoxy(0, 5);
}
