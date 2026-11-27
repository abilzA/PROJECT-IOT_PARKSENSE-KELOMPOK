# ParkSense 2 Slot - Demo Minggu 1

Proyek parkir memakai ESP32, dua sensor HC-SR04, empat LED, dan satu tombol. Firmware menampilkan telemetri JSON, menyediakan mode blocking/non-blocking untuk membandingkan respons tombol, serta tombol untuk mengganti interval telemetri 2000 ms ↔ 500 ms.

## Menjalankan Wokwi

1. Buka folder `ParkSenseRevisi` ini di VS Code.
2. Jalankan **PlatformIO: Build**. Build pertama mengunduh ArduinoJson dari PlatformIO Registry.
3. Buka `diagram.json`, lalu pilih **Wokwi: Start Simulator** atau tekan tombol hijau ▶.
4. Buka Serial Monitor dengan baud **115200**. Setiap baris yang dimulai `{` adalah satu objek JSON.
5. Klik sensor A/B saat simulasi berjalan untuk mengubah jarak. Nilai awal A=8 cm (terisi/merah), B=25 cm (kosong/hijau). Jarak ≤10 cm dianggap terisi.
6. Tekan tombol kuning di diagram untuk berganti interval telemetri 2000 ms dan 500 ms. Baris JSON `button_pressed` menunjukkan tombol dan interval aktif.

Untuk papan fisik, lihat `PANDUAN-WIRING-FISIK.md`.

## Uji blocking vs non-blocking

Di `src/main.cpp`, ubah `#define MODE_NON_BLOCKING 1` menjadi `0`, jalankan Build, dan ulangi tekanan tombol. Pada mode blocking, program sengaja menunggu dengan `delay()` sehingga event tombol dapat tertunda atau terlewat. Kembalikan nilainya ke `1`, Build ulang, lalu ulangi untuk mode non-blocking yang memakai `millis()` dan memeriksa tombol pada setiap putaran.

Pembacaan HC-SR04 menggunakan `pulseIn()` dengan batas 30 ms per sensor, sehingga mode non-blocking masih memiliki waktu tunggu singkat saat membaca sensor.

## Bentuk JSON

Telemetri memuat `event`, `seq`, `uptime_ms`, `mode`, interval, dan array `slots` berisi jarak serta status setiap slot. Ketika tombol ditekan, firmware mengirim event JSON tersendiri. Kecepatan Serial Monitor: 115200 baud.

## Git dan laporan

`.gitignore` sudah mengecualikan folder Build `.pio/` dan file `.env`. Kerangka pengamatan ada di `docs/laporan-minggu-01.md`; isi dengan hasil pengukuranmu sendiri. Panduan membuat repo dan branch kelompok ada di `docs/git-kelompok.md`. Repo daring dan commit masing-masing anggota tetap dibuat oleh kelompok menggunakan akun mereka.
