
#include <stdio.h>

struct Komponen {
    int id, stok, stokMin;
    char nama[50], kategori[30], lokasi[15], satuan[10], deskripsi[100];
    float harga;
};

struct Komponen data[100];
int jumlah = 0;

void bacaData() {
    FILE *file = fopen("data/komponen.txt", "r");
    char baris[300];

    if (file == NULL) {
        printf("File tidak ditemukan!\n");
        return;
    }

    while (fgets(baris, sizeof(baris), file) != NULL && jumlah < 100) {
        if (baris[0] == '#' || baris[0] == '\n') continue;

        if (sscanf(baris, "%d|%49[^|]|%29[^|]|%14[^|]|%9[^|]|%d|%d|%f|%99[^\n]",
            &data[jumlah].id, data[jumlah].nama, data[jumlah].kategori,
            data[jumlah].lokasi, data[jumlah].satuan, &data[jumlah].stok,
            &data[jumlah].stokMin, &data[jumlah].harga, data[jumlah].deskripsi) == 9)
            jumlah++;
    }

    fclose(file);
    printf("Berhasil membaca %d data.\n", jumlah);
}

void tampilkanData() {
    printf("\n%-4s %-25s %-15s %-10s %-8s\n", "ID", "NAMA", "KATEGORI", "LOKASI", "STOK");

    for (int i = 0; i < jumlah; i++)
        printf("%-4d %-25s %-15s %-10s %-8d\n",
            data[i].id, data[i].nama, data[i].kategori, data[i].lokasi, data[i].stok);
}

void cariKomponen() {
    int id, ketemu = 0;
    printf("Masukkan ID: ");
    scanf("%d", &id);

    for (int i = 0; i < jumlah; i++) {
        if (data[i].id == id) {
            printf("\nNama: %s\nKategori: %s\nLokasi: %s\nSatuan: %s\nStok: %d\nStok Minimum: %d\nHarga: Rp %.2f\nDeskripsi: %s\n",
                data[i].nama, data[i].kategori, data[i].lokasi, data[i].satuan,
                data[i].stok, data[i].stokMin, data[i].harga, data[i].deskripsi);
            ketemu = 1;
            break;
        }
    }

    if (!ketemu) printf("Komponen tidak ditemukan!\n");
}

void sortingStok() {
    struct Komponen temp;

    for (int i = 0; i < jumlah - 1; i++)
        for (int j = 0; j < jumlah - i - 1; j++)
            if (data[j].stok > data[j + 1].stok) {
                temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }

    printf("\nData berhasil diurutkan!\n");
    tampilkanData();
}

void laporanInventaris() {
    int total = 0, rendah = 0;

    for (int i = 0; i < jumlah; i++) {
        total += data[i].stok;
        if (data[i].stok <= data[i].stokMin) rendah++;
    }

    printf("\nJumlah komponen: %d\nTotal stok: %d\nStok rendah: %d\n",
        jumlah, total, rendah);
}

int main() {
    int pilih;
    bacaData();

    do {
        printf("\n===== ELECTROSTOCK =====\n");
        printf("1. Tampilkan Data\n2. Cari Komponen\n3. Sorting Stok\n4. Laporan Inventaris\n0. Keluar\nPilih: ");
        scanf("%d", &pilih);

        switch (pilih) {
            case 1: tampilkanData(); break;
            case 2: cariKomponen(); break;
            case 3: sortingStok(); break;
            case 4: laporanInventaris(); break;
            case 0: printf("Terima kasih!\n"); break;
            default: printf("Pilihan tidak valid!\n");
        }
    } while (pilih != 0);

    return 0;
}
