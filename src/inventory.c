#include <stdio.h>
#include <string.h>

#define MAKS 100

struct Komponen {
    int id, stok;
    char nama[60], lokasi[30], satuan[15], deskripsi[150];
};

struct Komponen data[MAKS];
int jumlah = 0;
const char *pathFile = "data/komponen.txt";

void tampilkanData(void) {
    int w[6] = {2, 4, 6, 6, 4, 9};
    char num[16];
    if (jumlah == 0) { printf("Data masih kosong!\n"); return; }
    for (int i = 0; i < jumlah; i++) {
        int l[6] = {snprintf(num, sizeof(num), "%d", data[i].id), (int)strlen(data[i].nama),
                    (int)strlen(data[i].lokasi), (int)strlen(data[i].satuan),
                    snprintf(num, sizeof(num), "%d", data[i].stok), (int)strlen(data[i].deskripsi)};
        for (int k = 0; k < 6; k++) if (l[k] > w[k]) w[k] = l[k];
    }
    printf("\n%-*s | %-*s | %-*s | %-*s | %-*s | %s\n", w[0], "ID", w[1], "NAMA", w[2], "LOKASI", w[3], "SATUAN", w[4], "STOK", "DESKRIPSI");
    for (int k = 0; k < 6; k++) {
        for (int j = 0; j < w[k] + (k == 0 || k == 5 ? 1 : 2); j++) putchar('-');
        putchar(k < 5 ? '+' : '\n');
    }
    for (int i = 0; i < jumlah; i++)
        printf("%-*d | %-*s | %-*s | %-*s | %-*d | %s\n",
               w[0], data[i].id, w[1], data[i].nama, w[2], data[i].lokasi,
               w[3], data[i].satuan, w[4], data[i].stok, data[i].deskripsi);
}

void cariKomponen(void) {
    char buf[64], sisa;
    int id, c;
    if (jumlah == 0) { printf("Data masih kosong!\n"); return; }
    while (printf("Masukkan ID: "), fgets(buf, sizeof(buf), stdin) != NULL) {
        if (!strchr(buf, '\n')) while ((c = getchar()) != '\n' && c != EOF) {}
        if (sscanf(buf, " %d %c", &id, &sisa) == 1) break;
        printf("Input harus berupa angka!\n");
    }
    for (int i = 0; i < jumlah; i++) {
        if (data[i].id == id) {
            printf("ID: %d\nNama: %s\nLokasi: %s\nSatuan: %s\nStok: %d\nDeskripsi: %s\n",
                   data[i].id, data[i].nama, data[i].lokasi, data[i].satuan, data[i].stok, data[i].deskripsi);
            return;
        }
    }
    printf("Komponen tidak ditemukan!\n");
}

void sortingStok(void) {
    struct Komponen temp;
    char buf[64], sisa;
    int mode = 0, c;
    if (jumlah == 0) { printf("Data masih kosong!\n"); return; }
    printf("Urutkan stok:\n1. Terkecil ke Terbesar\n2. Terbesar ke Terkecil\n3. Kembalikan ke Setelan Awal\n");
    while (printf("Pilih: "), fgets(buf, sizeof(buf), stdin) != NULL) {
        if (!strchr(buf, '\n')) while ((c = getchar()) != '\n' && c != EOF) {}
        if (sscanf(buf, " %d %c", &mode, &sisa) == 1) break;
        printf("Input harus berupa angka!\n");
    }
    if (mode < 1 || mode > 3) { printf("Pilihan tidak valid!\n"); return; }
    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            int tukar = (mode == 1) ? (data[j].stok > data[j + 1].stok)
                      : (mode == 2) ? (data[j].stok < data[j + 1].stok) : (data[j].id > data[j + 1].id);
            if (tukar) { temp = data[j]; data[j] = data[j + 1]; data[j + 1] = temp; }
        }
    }
    printf("%s", mode == 3 ? "\nUrutan data dikembalikan ke setelan awal!\n" : "\nData berhasil diurutkan!\n");
    tampilkanData();
}

void buatData(void) {
    struct Komponen baru, tmp[MAKS], swap;
    char buf[256], num[16], sisa;
    int c, maxId = 0, w[6] = {2, 4, 6, 6, 4, 9};
    if (jumlah >= MAKS) { printf("Kapasitas penuh!\n"); return; }
    for (int i = 0; i < jumlah; i++) if (data[i].id > maxId) maxId = data[i].id;
    baru.id = maxId + 1;

    const char *label[5] = {"Nama: ", "Lokasi: ", "Satuan: ", "Stok: ", "Deskripsi: "};
    char *tujuan[5] = {baru.nama, baru.lokasi, baru.satuan, NULL, baru.deskripsi};
    size_t maks[5] = {sizeof(baru.nama), sizeof(baru.lokasi), sizeof(baru.satuan), 0, sizeof(baru.deskripsi)};
    for (int i = 0; i < 5; i++) {
        while (printf("%s", label[i]), fgets(buf, sizeof(buf), stdin) != NULL) {
            if (!strchr(buf, '\n')) while ((c = getchar()) != '\n' && c != EOF) {}
            buf[strcspn(buf, "\r\n")] = '\0';
            if (i == 3) {
                if (sscanf(buf, " %d %c", &baru.stok, &sisa) == 1) break;
                printf("Input harus berupa angka!\n");
            } else if (buf[0] == '\0') printf("Input tidak boleh kosong!\n");
            else if (strchr(buf, '|')) printf("Input tidak boleh mengandung '|'!\n");
            else if (strlen(buf) >= maks[i]) printf("Input terlalu panjang (maks %zu karakter)!\n", maks[i] - 1);
            else { strcpy(tujuan[i], buf); break; }
        }
        if (feof(stdin)) return;
    }

    data[jumlah++] = baru;
    memcpy(tmp, data, (size_t)jumlah * sizeof(data[0]));
    for (int i = 0; i < jumlah - 1; i++)
        for (int j = 0; j < jumlah - i - 1; j++)
            if (tmp[j].id > tmp[j + 1].id) { swap = tmp[j]; tmp[j] = tmp[j + 1]; tmp[j + 1] = swap; }

    FILE *file = fopen(pathFile, "w");
    if (!file) { printf("Gagal membuka file untuk menyimpan!\n"); return; }
    fprintf(file, "# ======================================================================================================\n"
                  "# ELECTRONIC COMPONENT INVENTORY SYSTEM - Data File\n"
                  "# Format: ID | NAMA | LOKASI | SATUAN | STOK | DESKRIPSI\n"
                  "# ======================================================================================================\n\n");
    for (int i = 0; i < jumlah; i++) {
        int l[6] = {snprintf(num, sizeof(num), "%d", tmp[i].id), (int)strlen(tmp[i].nama),
                    (int)strlen(tmp[i].lokasi), (int)strlen(tmp[i].satuan),
                    snprintf(num, sizeof(num), "%d", tmp[i].stok), (int)strlen(tmp[i].deskripsi)};
        for (int k = 0; k < 6; k++) if (l[k] > w[k]) w[k] = l[k];
    }
    fprintf(file, "%-*s | %-*s | %-*s | %-*s | %-*s | %s\n", w[0], "ID", w[1], "NAMA", w[2], "LOKASI", w[3], "SATUAN", w[4], "STOK", "DESKRIPSI");
    for (int k = 0; k < 6; k++) {
        for (int j = 0; j < w[k] + (k == 0 || k == 5 ? 1 : 2); j++) fputc('-', file);
        fputc(k < 5 ? '+' : '\n', file);
    }
    for (int i = 0; i < jumlah; i++)
        fprintf(file, "%-*d | %-*s | %-*s | %-*s | %-*d | %s\n",
                w[0], tmp[i].id, w[1], tmp[i].nama, w[2], tmp[i].lokasi,
                w[3], tmp[i].satuan, w[4], tmp[i].stok, tmp[i].deskripsi);
    fflush(file); fclose(file);
    printf("Data berhasil ditambahkan dan disimpan ke file!\n");
}

int main(void) {
    FILE *file = fopen(pathFile, "r");
    char baris[512], bNama[80], bLok[50], bSat[30], bDesk[200], buf[64], sisa;
    int pilih = -1, c;
    if (!file) { pathFile = "../data/komponen.txt"; file = fopen(pathFile, "r"); }
    if (file) {
        while (fgets(baris, sizeof(baris), file) && jumlah < MAKS) {
            if (baris[0] == '#' || baris[0] == '-' || baris[0] == '\n' || baris[0] == '\r') continue;
            if (sscanf(baris, " %d | %79[^|]| %49[^|]| %29[^|]| %d | %199[^\r\n]",
                       &data[jumlah].id, bNama, bLok, bSat, &data[jumlah].stok, bDesk) == 6) {
                char *src[4] = {bNama, bLok, bSat, bDesk};
                char *dst[4] = {data[jumlah].nama, data[jumlah].lokasi, data[jumlah].satuan, data[jumlah].deskripsi};
                size_t maks[4] = {sizeof(data[0].nama), sizeof(data[0].lokasi), sizeof(data[0].satuan), sizeof(data[0].deskripsi)};
                for (int k = 0; k < 4; k++) {
                    size_t s = 0, len = strlen(src[k]);
                    while (len > 0 && (src[k][len - 1] == ' ' || src[k][len - 1] == '\t')) len--;
                    while (s < len && (src[k][s] == ' ' || src[k][s] == '\t')) s++;
                    len = (len > s) ? len - s : 0;
                    if (len >= maks[k]) len = maks[k] - 1;
                    memcpy(dst[k], src[k] + s, len);
                    dst[k][len] = '\0';
                }
                jumlah++;
            }
        }
        fclose(file);
    } else pathFile = "data/komponen.txt";

    do {
        printf("\n===== ELECTROSTOCK =====\n1. Buat Data\n2. Tampilkan Data\n3. Cari Komponen\n4. Sorting Stok\n0. Keluar\n");
        while (printf("Pilih: "), fgets(buf, sizeof(buf), stdin) != NULL) {
            if (!strchr(buf, '\n')) while ((c = getchar()) != '\n' && c != EOF) {}
            if (sscanf(buf, " %d %c", &pilih, &sisa) == 1) break;
            printf("Input harus berupa angka!\n");
        }
        if (feof(stdin)) break;
        if (pilih == 1) buatData();
        else if (pilih == 2) tampilkanData();
        else if (pilih == 3) cariKomponen();
        else if (pilih == 4) sortingStok();
        else if (pilih == 0) printf("Terima kasih!\n");
        else printf("Pilihan tidak valid!\n");
    } while (pilih != 0);
    return 0;
}
