# Latihan1

Project PlatformIO untuk ESP32-S3 DevKitC-1 yang menggunakan touch sensor bawaan di `GPIO 4 / T4` untuk mengganti warna RGB LED onboard di `GPIO 48`.

## Fitur

1. Membaca input touch kapasitif dari `T4`.
2. Mengganti warna RGB LED onboard setiap kali disentuh.
3. Menggunakan debounce sederhana supaya sentuhan lebih stabil.
4. Menampilkan log touch ke Serial Monitor.

## Hardware yang dipakai

1. ESP32-S3 DevKitC-1 N16R8
2. Kabel USB Type-C
3. Kabel jumper atau foil kecil untuk area touch

## Pin yang dipakai

1. `GPIO 48` untuk RGB LED onboard WS2812
2. `GPIO 4 / T4` untuk touch sensor

Catatan: untuk touch sensor, kamu bisa sambungkan kabel atau foil kecil ke `GPIO 4` supaya area sentuh lebih mudah dipakai.

## Dependency utama

Dependency eksternal yang dipakai di `platformio.ini`:

1. `adafruit/Adafruit NeoPixel`

## Struktur inti project

```text
Latihan1/
|- platformio.ini
|- src/
|  |- main.cpp
```

## Cara build dan upload

Jalankan dari folder project ini:

```powershell
pio run
pio run -t upload
pio device monitor
```

## Perilaku program saat ini

Saat board dinyalakan:

1. RGB LED langsung menyala pada warna awal.
2. Program membaca nilai touch dari `T4`.
3. Jika nilai touch turun di bawah threshold, warna LED pindah ke warna berikutnya.
4. Urutan warna akan berputar terus dalam array yang sudah ditentukan.

## Konfigurasi penting di kode

```cpp
#define RGB_LED_PIN   48
#define TOUCH_PIN     T4
#define TOUCH_THRESH  40000
#define DEBOUNCE_MS   300
```

Kalau touch terlalu sensitif atau kurang sensitif, sesuaikan nilai `TOUCH_THRESH`.

## Troubleshooting singkat

1. Kalau LED tidak berubah warna, cek apakah `Adafruit NeoPixel` sudah ter-install.
2. Kalau touch tidak terbaca, pastikan kamu menyentuh area `GPIO 4 / T4` dengan benar.
3. Kalau pembacaan terlalu sensitif atau tidak responsif, ubah nilai `TOUCH_THRESH`.
4. Kalau Serial Monitor menampilkan karakter aneh, cek baud rate `115200`.
5. Pastikan board yang dipilih di PlatformIO adalah `esp32-s3-devkitc-1`.