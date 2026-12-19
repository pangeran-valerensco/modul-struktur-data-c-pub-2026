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

int teksValid(const char *teks, int kapasitas)
{
    int panjang = strlen(teks);
    if (panjang == 0 || panjang >= kapasitas)
        return 0;
    if (teks[0] == ' ' || teks[panjang - 1] == ' ')
        return 0;

    for (int i = 0; i < panjang; i++) {
        unsigned char karakter = (unsigned char)teks[i];
        if (karakter == '/' || karakter < 32 || karakter == 127)
            return 0;
    }
    return 1;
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
