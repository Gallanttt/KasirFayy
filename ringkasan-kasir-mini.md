# Kasir Mini ESP32 (IoT)

Kasir sederhana berbasis ESP32 dengan LCD 16x2, 6 tombol, dan buzzer. Transaksi dikirim ke Firebase Realtime Database, dan diantrekan di ESP32 saat internet putus.

## Komponen dan pin

| Komponen | Pin ESP32 |
|---|---|
| Tombol Next, Prev | 13, 14 |
| Tombol Tambah, Kurang | 25, 26 |
| Tombol Reset, Selesai | 27, 32 |
| Buzzer | 18 |
| LCD I2C 16x2 (alamat 0x27) | SDA 21, SCL 22 |

Tombol memakai `INPUT_PULLUP`, jadi terbaca `LOW` saat ditekan.

## Menu

| Menu | Harga |
|---|---|
| Nasi Goreng | Rp15.000 |
| Mie Ayam | Rp12.000 |
| Soto Ayam | Rp13.000 |
| Es Teh | Rp5.000 |
| Es Jeruk | Rp6.000 |

## Cara pakai

1. Pilih menu dengan **Next** atau **Prev**.
2. Atur jumlah dengan **Tambah** atau **Kurang**.
3. Tekan **Selesai**. Transaksi berstatus `PENDING`.
4. Tahan **Selesai** 2 detik untuk `LUNAS`, atau tahan **Reset** 2 detik untuk `BATAL`.
5. Tekan **Prev** di layar bayar untuk mengubah pesanan.

## Alur data

`ESP32 → antrean di flash → Firebase → dashboard`

- Tiap transaksi punya nomor urut (`no`) dan ID unik.
- Data yang disimpan: `no`, `status`, `total`, `waktu`, `waktuKirim`, `item`.
- Jam diambil dari NTP (WIB). Kalau belum sinkron, `waktu` bernilai `0`.
- Antrean offline maksimal 30 transaksi (`SLOT`). Kalau penuh, data tertimpa dan muncul peringatan di Serial Monitor.
- Pesanan yang belum selesai tetap tersimpan saat listrik mati.

## Pengaturan sebelum upload

- `WIFI_SSID` dan `WIFI_PASS`: hotspot 2,4 GHz.
- `WIFI_KANAL`: `0` untuk alat asli, `6` untuk Wokwi (`Wokwi-GUEST`, tanpa password).
- `FIREBASE_URL`: URL database, tanpa `/` di akhir.
- Library: `LiquidCrystal_I2C`.
- Serial Monitor: 115200.

## Perbaikan error LEDC

`tone()` dan `noTone()` diganti dengan LEDC langsung (`ledcAttach` sekali di `setup()`, lalu `ledcWriteTone`). Mendukung core ESP32 2.x dan 3.x.

## Status

- [ ] Kode terbaru dikompilasi dan diuji di alat
- [ ] Error LEDC dipastikan hilang
- [ ] Data masuk ke Firebase
- [ ] Dashboard dibuat

## Catatan dan pengembangan

- Koneksi HTTPS memakai `setInsecure()` (sertifikat tidak diperiksa), cukup untuk prototipe.
- Aturan database yang terbuka hanya untuk uji coba. Amankan sebelum dipakai sungguhan.
- Opsional: RTC DS3231 (jam saat tanpa internet), LittleFS atau microSD (antrean lebih banyak).
