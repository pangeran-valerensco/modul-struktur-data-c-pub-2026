#include "layanan.h"
#include <stdio.h>

// ========== FUNCTION MUAT ANTREAN ==========
int muatAntrean(Antrean *antrean) {
    FILE *file = fopen("data/antrean.txt", "r");
    if (file == NULL) {
        printf("File data/antrean.txt gagal dibuka.\n");
        return 0;
    }
    int berhasil = 1, hasil;
    Peserta p;
    char nomor[7];
    // Nama dan topik sudah divalidasi saat input aplikasi.
    while ((hasil = fscanf(file, "%6[0-9]/%40[^/\r\n]/%40[^/\r\n]\n",
                           nomor, p.nama, p.topik)) == 3) {
        p.nomor = 0;
        if (antrean->jumlah >= 100) {
            berhasil = 0;
            break;
        }
        for (int i = 0; nomor[i] != '\0'; i++)
            p.nomor = p.nomor * 10 + nomor[i] - '0';
        if (p.nomor == 0 || (antrean->tail != NULL && p.nomor <= antrean->tail->peserta.nomor))
            berhasil = 0;
        if (!berhasil || !enqueue(antrean, p)) {
            berhasil = 0;
            break;
        }
    }
    if (hasil != EOF)
        berhasil = 0;
    if (ferror(file)) // Periksa apakah pembacaan berhenti karena kesalahan
        berhasil = 0;
    if (fclose(file) != 0)
        berhasil = 0;
    if (!berhasil)
        printf("Gagal memuat baris %d: periksa format, kapasitas atau memori.\n", antrean->jumlah + 1);
    return berhasil;
}

// ========== FUNCTION SIMPAN ANTREAN ==========
int simpanAntrean(Antrean *antrean) {
    FILE *file;
    Simpul *p;
    int berhasil = 1;

    // Mode w mengganti isi file dengan keadaan antrean terbaru.
    file = fopen("data/antrean.txt", "w");
    if (file == NULL)
        return 0;

    p = antrean->head;
    while (p != NULL) {
        if (fprintf(file, "%d/%s/%s\n", p->peserta.nomor,
                    p->peserta.nama, p->peserta.topik) < 0) {
            berhasil = 0;
            break;
        }
        p = p->next;
    }
    if (fclose(file) != 0)
        berhasil = 0;
    return berhasil;
}
