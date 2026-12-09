#include <stdio.h>
#define MAKS 100

struct Komponen {
    int id, stok, stokMin;
    char nama[50], kategori[30], lokasi[15], satuan[10], deskripsi[100];
    float harga;
};

struct Komponen data[MAKS];
int jumlah = 0;

void tampilkanData() {
    FILE *file = fopen("data/komponen.txt", "r");
    char baris[300];

    if (file == NULL) {
        printf("File tidak ditemukan!\n");
        return;
    }

    jumlah = 0;

    while (fgets(baris, 300, file) != NULL && jumlah < MAKS) {
        if (baris[0] == '#' || baris[0] == '\n') continue;

        if (sscanf(baris, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%d|%d|%f|%[^\n]",
            &data[jumlah].id, data[jumlah].nama,
            data[jumlah].kategori, data[jumlah].lokasi,
            data[jumlah].satuan, &data[jumlah].stok,
            &data[jumlah].stokMin, &data[jumlah].harga,
            data[jumlah].deskripsi) == 9) {
            jumlah++;
        }
    }

    fclose(file);

    if (jumlah == 0) {
        printf("Data masih kosong!\n");
        return;
    }

    printf("\nID | NAMA | KATEGORI | LOKASI | STOK\n");

    for (int i = 0; i < jumlah; i++) {
        printf("%d | %s | %s | %s | %d\n",
            data[i].id, data[i].nama,
            data[i].kategori, data[i].lokasi,
            data[i].stok);
    }
}

void cariKomponen() {
    int id;

    if (jumlah == 0) {
        printf("Data masih kosong!\n");
        return;
    }

    printf("Masukkan ID: ");
    scanf("%d", &id);

    for (int i = 0; i < jumlah; i++) {
        if (data[i].id == id) {
            printf("Nama: %s\n", data[i].nama);
            printf("Kategori: %s\n", data[i].kategori);
            printf("Lokasi: %s\n", data[i].lokasi);
            printf("Satuan: %s\n", data[i].satuan);
            printf("Stok: %d\n", data[i].stok);
            printf("Stok Minimum: %d\n", data[i].stokMin);
            printf("Harga: Rp %.2f\n", data[i].harga);
            printf("Deskripsi: %s\n", data[i].deskripsi);
            return;
        }
    }

    printf("Komponen tidak ditemukan!\n");
}


void sortingStok() {
    struct Komponen temp;

    if (jumlah == 0) {
        printf("Data masih kosong!\n");
        return;
    }
    
    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            if (data[j].stok > data[j + 1].stok) {
                temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }

    printf("\nData berhasil diurutkan!\n");
    printf("\nID | NAMA | KATEGORI | LOKASI | STOK\n");

    for (int i = 0; i < jumlah; i++) {
        printf("%d | %s | %s | %s | %d\n",
            data[i].id, data[i].nama,
            data[i].kategori, data[i].lokasi,
            data[i].stok);
    }
}


void buatData() {
    int id;

    if (jumlah >= MAKS) {
        printf("Kapasitas penuh!\n");
        return;
    }

    printf("ID: ");
    scanf("%d", &id);

    for (int i = 0; i < jumlah; i++) {
        if (data[i].id == id) {
            printf("ID sudah dipakai!\n");
            return;
        }
    }

    data[jumlah].id = id;
    printf("Nama: ");
    scanf(" %49[^\n]", data[jumlah].nama);
    printf("Kategori: ");
    scanf(" %29[^\n]", data[jumlah].kategori);
    printf("Lokasi: ");
    scanf(" %14[^\n]", data[jumlah].lokasi);
    printf("Satuan: ");
    scanf(" %9[^\n]", data[jumlah].satuan);
    printf("Stok: ");
    scanf("%d", &data[jumlah].stok);
    printf("Stok Minimum: ");
    scanf("%d", &data[jumlah].stokMin);
    printf("Harga: ");
    scanf("%f", &data[jumlah].harga);
    printf("Deskripsi: ");
    scanf(" %99[^\n]", data[jumlah].deskripsi);

    // Simpan ke file
    FILE *file = fopen("data/komponen.txt", "a");
    if (file == NULL) {
        printf("Gagal membuka file untuk menyimpan!\n");
        return;
    }

    fprintf(file, "%d|%s|%s|%s|%s|%d|%d|%.2f|%s\n",
            data[jumlah].id, data[jumlah].nama, data[jumlah].kategori,
            data[jumlah].lokasi, data[jumlah].satuan, data[jumlah].stok,
            data[jumlah].stokMin, data[jumlah].harga, data[jumlah].deskripsi);
    fclose(file);

    jumlah++;
    printf("Data berhasil ditambahkan dan disimpan ke file!\n");
}

int main() {
    int pilih;

    do {
        printf("\n===== ELECTROSTOCK =====\n");
        printf("1. Tampilkan Data\n2. Cari Komponen\n");
        printf("3. Sorting Stok\n4. Buat Data\n0. Keluar\n");
        printf("Pilih: ");
        scanf("%d", &pilih);

        if (pilih == 1) tampilkanData();
        else if (pilih == 2) cariKomponen();
        else if (pilih == 3) sortingStok();
        else if (pilih == 4) buatData();
        else if (pilih == 0) printf("Terima kasih!\n");
        else printf("Pilihan tidak valid!\n");
    } while (pilih != 0);

    return 0;
}