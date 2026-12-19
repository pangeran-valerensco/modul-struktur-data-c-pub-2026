typedef struct {
    char pengguna[21];
    char nama[51];
    char sandi[20];
    char peran;
} Akun;

typedef struct {
    char kode[5];
    char nama[51];
    char kategori[25];
    int total;
} Barang;

typedef struct {
    int id;
    char pengguna[21];
    char kode[5];
} Pinjaman;

typedef struct Pengajuan {
    char kode[5];
    char pengguna[21];
    struct Pengajuan *next;
} Pengajuan;

typedef struct {
    Akun akun[100];
    int jumlahAkun;
    Barang barang[100];
    int jumlahBarang;
    Pinjaman pinjaman[100];
    int jumlahPinjaman;
    Pengajuan *head, *tail;
} Data;

int cariAkun(const Akun akun[], int jumlah, const char *pengguna);
int kodeBarangValid(char kode[]);
int cariKodeBarang(const Barang barang[], int jumlah, const char *kode);
int namaBarangCocok(const char *nama, const char *kata);
int cariNamaBarang(const Barang barang[], int jumlah, const char *nama);
void urutkanBarang(Barang daftar[], int jumlah);

int muatData(Data *data);
int simpanAkunBaru(const Akun *akun);
int simpanBarangBaru(const Barang *barang);
int simpanInventaris(const Data *data);

int enqueue(Data *data, const char *kode, const char *pengguna);
void kosongkanAntrean(Data *data);
int posisiPengajuan(const Data *data, const char *kode, const char *pengguna);
int ajukanPeminjaman(Data *data, const char *pengguna);
int lihatPengajuan(Data *data, const char *pengguna);
int simpanPengajuan(const Pengajuan *pengajuan);
void detail(const char *label, const char *isi);
int pilihBarang(const Data *data, const char *judul, const char *pesan);
int konfirmasi(const char *tindakan);

int cariIdPinjam(const Data *data, int id);
int jumlahDipinjam(const Data *data, const char *kode, const char *pengguna);
int lihatPinjaman(Data *data, const char *pengguna);
int simpanTransaksi(const Data *data, int ubahAntrean, int ubahPinjaman);
