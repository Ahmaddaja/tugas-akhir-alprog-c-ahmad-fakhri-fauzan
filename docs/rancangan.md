
void sortingStok() {
    struct Komponen temp;

    if (jumlah == 0) {
        printf("Data masih kosong!\n");
        return;
    }

    // Proses Bubble Sort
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

    // Menampilkan hasil sorting
    for (int i = 0; i < jumlah; i++) {
        printf("%d | %s | %s | %s | %d\n",
            data[i].id, data[i].nama,
            data[i].kategori, data[i].lokasi,
            data[i].stok);
    }
}
