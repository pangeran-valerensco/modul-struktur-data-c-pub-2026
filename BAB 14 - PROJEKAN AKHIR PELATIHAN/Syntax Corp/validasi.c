#include "validasi.h"
#include <ctype.h>
#include <string.h>

int bacaBilangan(const char *teks, int *nilai)
{
    if (!*teks)
        return 0;
    int angka = 0;
    for (int i = 0; teks[i]; i++) {
        if (!isdigit((unsigned char)teks[i]))
            return 0;

        int digit = teks[i] - '0';
        // Periksa batas int 32-bit sebelum mengalikan dengan 10.
        if (angka > (2147483647 - digit) / 10)
            return 0;
        angka = angka * 10 + digit;
    }
    *nilai = angka;
    return 1;
}

void pangkasSpasi(char *teks)
{
    int awal = 0, panjang = (int)strlen(teks);
    while (awal < panjang && isspace((unsigned char)teks[awal]))
        awal++;
    while (panjang > awal && isspace((unsigned char)teks[panjang - 1]))
        panjang--;
    for (int i = awal; i < panjang; i++)
        teks[i - awal] = teks[i];
    teks[panjang - awal] = '\0';
}

int teksValid(const char *teks, int kapasitas)
{
    if (!*teks || (int)strlen(teks) >= kapasitas)
        return 0;

    for (const char *p = teks; *p; p++) {
        unsigned char karakter = (unsigned char)*p;
        if (karakter == '/' || karakter < 32 || karakter == 127)
            return 0;
    }
    return 1;
}

int tanggalValid(const char *teks)
{
    if (strlen(teks) != 10)
        return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (teks[i] != '-')
                return 0;
        } else if (!isdigit((unsigned char)teks[i])) {
            return 0;
        }
    }

    int tahun = 0;
    for (int i = 0; i < 4; i++)
        tahun = tahun * 10 + teks[i] - '0';
    int bulan = (teks[5] - '0') * 10 + (teks[6] - '0');
    int hari = (teks[8] - '0') * 10 + (teks[9] - '0');
    if (tahun < 1 || bulan < 1 || bulan > 12)
        return 0;

    const int hariPerBulan[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int batas = hariPerBulan[bulan - 1];
    if (bulan == 2 && tahun % 4 == 0 && (tahun % 100 != 0 || tahun % 400 == 0))
        batas++;
    if (hari >= 1 && hari <= batas)
        return 1;
    return 0;
}

int karakterNamaAkun(int tombol)
{
    if (isalpha(tombol) || isdigit(tombol) || tombol == '_')
        return 1;
    return 0;
}

int karakterSandi(int tombol)
{
    if (isalpha(tombol) || isdigit(tombol) || tombol == '!' || tombol == '@' ||
        tombol == '#' || tombol == '$' || tombol == '%')
        return 1;
    return 0;
}

int sandiValid(const char *teks)
{
    int panjang = 0, adaHuruf = 0, adaAngka = 0;
    while (teks[panjang] != '\0') {
        unsigned char tombol = (unsigned char)teks[panjang++];
        if (!karakterSandi(tombol))
            return 0;
        if (isalpha(tombol))
            adaHuruf = 1;
        if (isdigit(tombol))
            adaAngka = 1;
    }
    if (panjang >= 6 && panjang < 20 && adaHuruf == 1 && adaAngka == 1)
        return 1;
    return 0;
}

int pisahkanKolom(char baris[], char *kolom[], int jumlah)
{
    for (int i = 0; i < jumlah; i++) {
        char *pemisah = strchr(baris, '/');
        kolom[i] = baris;
        if (i < jumlah - 1) {
            if (pemisah == NULL)
                return 0;
            *pemisah = '\0';
            baris = pemisah + 1;
        } else if (pemisah != NULL) {
            return 0;
        }
        pangkasSpasi(kolom[i]);
    }
    return 1;
}
