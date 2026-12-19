#include "syntax.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

const Akun *cariAkun(const Data *data, const char *nama)
{
    for (int i = 0; i < data->jumlahAkun; i++) {
        if (strcmp(data->akun[i].nama, nama) == 0)
            return &data->akun[i];
    }
    return NULL;
}

const Pengurus *cariPengurus(const Data *data, int id)
{
    for (int i = 0; i < data->jumlahPengurus; i++) {
        if (data->pengurus[i].id == id)
            return &data->pengurus[i];
    }
    return NULL;
}

Kegiatan *cariKegiatan(Data *data, int id)
{
    for (int i = 0; i < data->jumlahKegiatan; i++) {
        if (data->kegiatan[i].id == id)
            return &data->kegiatan[i];
    }
    return NULL;
}

Penugasan *cariDalamDaftar(Penugasan *node, int idPengurus)
{
    while (node) {
        if (node->idPengurus == idPengurus)
            return node;
        node = node->next;
    }
    return NULL;
}

Penugasan *cariPenugasan(const Kegiatan *kegiatan, int idPengurus)
{
    Penugasan *node = cariDalamDaftar(kegiatan->petugas, idPengurus);
    if (node)
        return node;
    return cariDalamDaftar(kegiatan->front, idPengurus);
}

int hitungPetugas(const Kegiatan *kegiatan)
{
    int jumlah = 0;
    for (const Penugasan *node = kegiatan->petugas; node; node = node->next)
        jumlah++;
    return jumlah;
}

void pasangPetugas(Kegiatan *kegiatan, Penugasan *baru)
{
    if (!kegiatan->petugas) {
        kegiatan->petugas = baru;
    } else {
        Penugasan *akhir = kegiatan->petugas;
        while (akhir->next)
            akhir = akhir->next;
        akhir->next = baru;
    }
}

void enqueue(Kegiatan *kegiatan, Penugasan *baru)
{
    if (kegiatan->rear)
        kegiatan->rear->next = baru;
    else
        kegiatan->front = baru;
    kegiatan->rear = baru;
}

Penugasan *dequeue(Kegiatan *kegiatan)
{
    Penugasan *depan = kegiatan->front;
    if (depan) {
        kegiatan->front = depan->next;
        if (!kegiatan->front)
            kegiatan->rear = NULL;
        depan->next = NULL;
    }
    return depan;
}

int tambahPenugasan(Kegiatan *kegiatan, int idPengurus, const char *tugas, int menunggu)
{
    Penugasan *baru = (Penugasan *)malloc(sizeof(Penugasan));
    if (!baru)
        return 0;

    baru->idPengurus = idPengurus;
    strcpy(baru->tugas, tugas);
    baru->next = NULL;
    if (menunggu)
        enqueue(kegiatan, baru);
    else
        pasangPetugas(kegiatan, baru);
    return 1;
}

int lepasPenugasan(Kegiatan *kegiatan, int idPengurus)
{
    Penugasan *sebelum = NULL;
    Penugasan *node = kegiatan->petugas;
    while (node && node->idPengurus != idPengurus) {
        sebelum = node;
        node = node->next;
    }

    if (node) {
        if (sebelum)
            sebelum->next = node->next;
        else
            kegiatan->petugas = node->next;
        free(node);
        Penugasan *pengganti = dequeue(kegiatan);
        if (pengganti)
            pasangPetugas(kegiatan, pengganti);
        return 1;
    }

    sebelum = NULL;
    node = kegiatan->front;
    while (node && node->idPengurus != idPengurus) {
        sebelum = node;
        node = node->next;
    }
    if (!node)
        return 0;
    if (sebelum)
        sebelum->next = node->next;
    else
        kegiatan->front = node->next;
    if (node == kegiatan->rear)
        kegiatan->rear = sebelum;
    free(node);
    return 1;
}

void bebaskanData(Data *data)
{
    for (int i = 0; i < data->jumlahKegiatan; i++) {
        Kegiatan *kegiatan = &data->kegiatan[i];
        while (kegiatan->petugas) {
            Penugasan *node = kegiatan->petugas;
            kegiatan->petugas = node->next;
            free(node);
        }
        while (kegiatan->front)
            free(dequeue(kegiatan));
    }
}

int bandingRekap(BarisRekap a, BarisRekap b, int menurutDivisi)
{
    if (menurutDivisi) {
        int bedaDivisi = strcmp(a.pengurus->divisi, b.pengurus->divisi);
        if (bedaDivisi)
            return bedaDivisi;
    }
    return strcmp(a.pengurus->nama, b.pengurus->nama);
}

void urutkanRekap(BarisRekap baris[], int jumlah, int menurutDivisi)
{
    for (int i = 1; i < jumlah; i++) {
        BarisRekap kunci = baris[i];
        int j = i;
        while (j > 0 && bandingRekap(baris[j - 1], kunci, menurutDivisi) > 0) {
            baris[j] = baris[j - 1];
            j--;
        }
        baris[j] = kunci;
    }
}
