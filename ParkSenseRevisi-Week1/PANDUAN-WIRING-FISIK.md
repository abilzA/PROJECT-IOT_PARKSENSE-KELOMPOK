# Panduan memasang kabel ParkSense (2 sensor)

Cabut daya ESP32 saat merangkai. Gunakan breadboard. Satukan GND ESP32, kedua sensor, dan semua LED pada rel GND yang sama.

## Sensor A dan B

Untuk kedua HC-SR04: VCC → 5V/VIN ESP32; GND → GND bersama.

| Slot | TRIG sensor → ESP32 | ECHO sensor → pembagi tegangan → ESP32 |
|---|---|---|
| A | TRIG → GPIO18 | ECHO melalui pembagi → GPIO34 |
| B | TRIG → GPIO19 | ECHO melalui pembagi → GPIO35 |

Pembagi tegangan dipasang sendiri pada setiap sensor:

```text
ECHO sensor ──[1 kΩ]──●── GPIO ESP32 (34 atau 35)
                       │
                     [2 kΩ]
                       │
                      GND
```

Jangan sambungkan ECHO langsung ke GPIO ESP32.

## Penempatan sensor

Pasang satu sensor di ujung setiap slot, menghadap ke area kendaraan dan ke bagian bumper yang akan dideteksi. Pasang keduanya pada ketinggian dan sudut yang serupa, mengarah lurus ke target, serta kokoh dan tidak terhalang. Atur jarak pemasangan agar kendaraan yang sudah parkir berada dalam ambang deteksi firmware (10 cm); uji dan sesuaikan posisi sebelum mengunci dudukan. Beri jarak antar sensor agar pantulan tidak mudah tertukar.

## LED

Rangkai GPIO → resistor seri 220 Ω → kaki panjang/anoda LED; kaki pendek/katoda LED → GND.

| Slot | LED hijau | LED merah |
|---|---:|---:|
| A | GPIO23 | GPIO22 |
| B | GPIO25 | GPIO26 |

Sebelum menyalakan, pastikan tiap LED punya resistor, kedua ECHO punya pembagi 1 kΩ/2 kΩ, semua GND tersambung, dan tidak ada kabel 5V yang menyentuh GPIO. Setelah dicek, sambungkan ESP32 melalui USB, unggah dengan **PlatformIO: Upload**, lalu buka monitor pada 115200 baud.

## Tombol demo Minggu 1

Sambungkan satu kaki pushbutton ke GPIO15 dan kaki lainnya ke GND. Firmware memakai `INPUT_PULLUP`, jadi resistor tombol tambahan tidak dibutuhkan. Jangan menekan tombol ketika board dinyalakan atau di-reset; jika board fisik sulit boot, lepaskan tombol saat proses boot.
