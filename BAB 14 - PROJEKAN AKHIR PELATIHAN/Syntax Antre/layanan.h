// ========== STRUKTUR DATA ANTREAN ==========
typedef struct {
    int nomor;
    char nama[41];
    char topik[41];
} Peserta;

typedef struct Simpul {
    Peserta peserta;
    struct Simpul *next; // Alamat peserta berikutnya dalam antrean
} Simpul;

typedef struct {
    Simpul *head, *tail;
    int jumlah;
} Antrean;

// ========== PROTOTIPE FUNCTION ==========
int pilihMenu(int maksimum);
void inputTeks(char teks[], int kapasitas, char jenis);
void gotoxy(int x, int y);
void getxy(int *x, int *y);
int enqueue(Antrean *antrean, Peserta peserta);
void dequeue(Antrean *antrean);
int salinAntrean(Antrean *antrean, Peserta daftar[]);
int cariNama(Peserta daftar[], int jumlah, char nama[], Peserta hasil[]);
void urutNama(Peserta daftar[], int jumlah);
int tampilDaftar(Peserta daftar[], int jumlah, int pilih);
int muatAntrean(Antrean *antrean);
int simpanAntrean(Antrean *antrean);
void layar(char judul[]);
int login();
