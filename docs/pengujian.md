# PENGUJIAN PROGRAM

## 1. Pengujian Pembacaan Data
- Memastikan program dapat membaca data dari `komponen.txt`.
- Memastikan baris kosong dan komentar dilewati.
- Memastikan program tetap berjalan ketika file tidak ditemukan.

## 2. Pengujian Menampilkan Data
- Memastikan seluruh data komponen dapat ditampilkan.
- Memastikan tampilan tabel menyesuaikan panjang teks.
- Memastikan pesan data kosong muncul ketika belum ada data.

## 3. Pengujian Pencarian Komponen
- Mencari komponen menggunakan ID yang tersedia.
- Memasukkan ID yang tidak ditemukan.
- Memasukkan input selain angka.
- Memastikan pencarian berjalan ketika data tersedia.

## 4. Pengujian Sorting Stok
- Mengurutkan stok dari terkecil ke terbesar.
- Mengurutkan stok dari terbesar ke terkecil.
- Mengembalikan urutan berdasarkan ID.
- Menguji pilihan sorting yang tidak valid.

## 5. Pengujian Penambahan Data
- Menambahkan data komponen baru.
- Memastikan setiap kolom wajib diisi.
- Menguji input yang mengandung karakter `|`.
- Menguji input teks yang melebihi batas karakter.
- Menguji input stok selain angka.
- Memastikan data berhasil disimpan ke `komponen.txt`.
- Menguji kondisi kapasitas data penuh.

## 6. Pengujian Menu dan Validasi
- Memastikan setiap menu menjalankan fungsi yang sesuai.
- Menguji pilihan menu yang tidak tersedia.
- Memastikan input selain angka ditolak.
- Memastikan program berhenti ketika memilih menu keluar.

## 7. Pengujian Penyimpanan
- Memastikan data baru tersimpan dalam file.
- Memastikan data tetap tersedia setelah program dijalankan ulang.
- Memastikan hasil sorting tidak mengubah urutan penyimpanan data berdasarkan ID.