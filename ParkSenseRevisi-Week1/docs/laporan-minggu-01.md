# Laporan Minggu 1 - ParkSense (Adaptasi)

Nama kelompok: …  
Anggota dan peran: …  
Tanggal uji: …

## Tabel pengamatan blocking vs non-blocking

Isi hasil berdasarkan percobaan sendiri di Wokwi. Jangan mengarang angka pengukuran.

| Parameter | Blocking (`MODE_NON_BLOCKING 0`) | Non-blocking (`MODE_NON_BLOCKING 1`) | Catatan |
|---|---|---|---|
| Rata-rata jeda respons tombol | … ms | … ms | Ukur dari tombol ditekan sampai event JSON muncul. |
| Jumlah tekanan cepat yang terdeteksi | …/5 | …/5 | Gunakan pola tekanan yang sama pada kedua mode. |
| Contoh baris JSON telemetri | … | … | Salin dari Serial Monitor. |
| Interval setelah tombol ditekan | … ms | … ms | Seharusnya berganti 2000 ms ↔ 500 ms. |

## Bukti

- Build berhasil: …
- Rangkaian Wokwi: …
- Serial Monitor menampilkan JSON: …
- Tautan repo dan branch kelompok: …

## Ringkasan

Jelaskan bagaimana jarak HC-SR04 mengubah status slot dan LED, bentuk keluaran JSON, serta perbedaan respons tombol pada kedua mode: …
