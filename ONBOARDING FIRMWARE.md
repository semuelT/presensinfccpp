# Onboarding: Firmware Sistem Presensi NFC

**Author:** Semuel Julio Tangkuman  
**Platform:** ESP32 (Arduino framework)  
**Library utama:** Adafruit PN532, ArduinoJson, HTTPClient

---

## Gambaran Umum

Firmware ini dijalankan pada mikrokontroler ESP32 yang berperan sebagai **perangkat pembaca NFC** untuk sistem presensi. Alurnya secara singkat:

1. Perangkat boot, inisialisasi modul NFC (PN532) via I2C.
2. Terhubung ke WiFi.
3. Autentikasi ke backend untuk mendapatkan token akses (`AUTH_TOKEN`).
4. Loop utama: menunggu kartu/HP yang didekatkan, membaca token HCE, lalu mengirimnya ke backend.
5. Backend memvalidasi token dan mencatat presensi.
6. Buzzer memberikan umpan balik audio (sukses / error / duplikat).
7. Secara berkala mengirim health ping dan mengecek status koneksi WiFi.

---

## Struktur Modul

```
firmware/
├── firmware.ino       # Entry point: setup() dan loop()
├── config.h / .cpp    # Semua konstanta dan konfigurasi global
├── buzzer.h / .cpp    # Kontrol buzzer (umpan balik audio)
├── nfc_reader.h / .cpp  # Komunikasi dengan modul PN532
├── wifi_manager.h / .cpp # Koneksi dan pengecekan WiFi
└── backend_api.h / .cpp  # Semua komunikasi HTTP ke backend
```

---

## Konfigurasi Hardware

| Komponen | Pin ESP32 |
|---|---|
| PN532 SDA (I2C) | GPIO 8 |
| PN532 SCL (I2C) | GPIO 9 |
| PN532 IRQ | Tidak digunakan (-1) |
| PN532 RESET | Tidak digunakan (-1) |
| Buzzer | GPIO 6 |

> PN532 dikomunikasikan melalui **I2C** menggunakan `Wire.begin(SDA, SCL)`.

---

## Konfigurasi Jaringan & Backend

Semua nilai konfigurasi didefinisikan di [firmware/config.cpp](firmware/config.cpp):

| Parameter | Nilai Default |
|---|---|
| `WIFI_SSID` | `"samT"` |
| `API_BASE_URL` | URL Codespace GitHub (port 8090) |
| `API_ENDPOINT_ABSENSI` | `/api/absensi` |
| `API_ENDPOINT_DEVICES` | `/api/collections/devices/records` |
| `API_AUTH_EMAIL` | `jane@lily.com` |
| `DEVICE_IDENTIFIER` | `"NFC-Reader-01"` |
| `PING_INTERVAL_MS` | 60.000 ms (1 menit) |
| `WIFI_CHECK_INTERVAL` | 30.000 ms (30 detik) |

> **Catatan:** Password WiFi saat ini kosong. Sesuaikan `WIFI_SSID` dan `WIFI_PASSWORD` di `config.cpp` sebelum deployment.

---

## Penjelasan Tiap Modul

### `firmware.ino` — Entry Point

Berisi dua fungsi utama Arduino:

**`setup()`**
- Inisialisasi buzzer.
- Mulai I2C dan modul PN532.
- Jika PN532 gagal ditemukan → loop tak terbatas sambil bunyi error.
- Terhubung ke WiFi.
- Autentikasi ke backend dan simpan `AUTH_TOKEN`.
- Jika autentikasi gagal → loop tak terbatas sambil bunyi error.
- Bunyi sukses tanda siap beroperasi.

**`loop()`**
- Setiap 30 detik: cek WiFi, sambung ulang jika terputus.
- Setiap 60 detik: kirim health ping ke backend.
- Setiap iterasi: coba baca kartu HCE. Jika ada token:
  - Kirim ke backend → sukses: `attendanceCount++`, bunyi sukses.
  - Gagal: `errorCount++`, bunyi error.
  - Jeda 2 detik sebelum scan berikutnya.

---

### `config.h / config.cpp` — Konfigurasi Global

Mendefinisikan semua konstanta dan variabel global yang dipakai modul lain:
- Kredensial WiFi.
- URL dan endpoint API backend.
- Identifikasi perangkat.
- Pin hardware (buzzer, PN532).
- AID (Application Identifier) untuk komunikasi HCE: `F0 01 02 03 04 05 06`.
- `AUTH_TOKEN` — string yang diisi saat runtime setelah autentikasi berhasil.

---

### `buzzer.h / buzzer.cpp` — Modul Buzzer

Menghasilkan nada menggunakan teknik bit-banging pada pin digital (frekuensi ~2 kHz).

| Fungsi | Pola | Artinya |
|---|---|---|
| `buzzerInit()` | 1 beep pendek saat startup | Perangkat menyala |
| `beepSuccess()` | 2 beep pendek | Presensi berhasil dicatat |
| `beepError()` | 3 beep panjang | Terjadi error |
| `beepDuplicate()` | 1 beep sedang | Presensi sudah tercatat sebelumnya |

> Karena menggunakan bit-banging (bukan `tone()`), buzzer bersifat blocking selama nada berbunyi.

---

### `nfc_reader.h / nfc_reader.cpp` — Modul NFC

Mengelola komunikasi dengan modul **Adafruit PN532**.

**`nfcInit(nfc)`**  
Menginisialisasi chip PN532, memverifikasi firmware, dan mengkonfigurasi mode SAM.

**`readHCECard(nfc)`**  
Membaca token dari HP Android yang menjalankan aplikasi HCE (Host Card Emulation):
1. Deteksi passive target (HP/kartu NFC).
2. Kirim APDU `SELECT AID` dengan AID kustom `F0010203040506`.
3. Jika response `90 00` (sukses), ekstrak data token.
4. Jika token kosong dari SELECT, coba lagi dengan perintah `READ BINARY`.
5. Kembalikan token sebagai `String`. Kembalikan `""` jika gagal.

> Modul ini juga memiliki deklarasi `readMifareCard()` di header untuk dukungan kartu fisik MIFARE, tetapi belum diimplementasikan di `.cpp`.

---

### `wifi_manager.h / wifi_manager.cpp` — Modul WiFi

**`connectWiFi()`**  
Mencoba terhubung ke WiFi hingga 20 kali (10 detik total). Tidak ada mekanisme retry otomatis di sini — retry diatur oleh `loop()` di `firmware.ino`.

**`isWiFiConnected()`**  
Wrapper tipis untuk `WiFi.status() == WL_CONNECTED`.

---

### `backend_api.h / backend_api.cpp` — Modul API Backend

Semua request HTTP ke backend PocketBase menggunakan `HTTPClient` dan `ArduinoJson`.

**`authenticateWithEmail()`**  
- `POST /api/collections/readers/auth-with-password`
- Body: `{ "identity": ..., "password": ... }`
- Sukses (HTTP 200): kembalikan token JWT.
- Gagal (HTTP 400): bunyi error, kembalikan string kosong.

**`sendAttendanceToBackend(token)`**  
- `POST /api/absensi?token=<token>`
- Header: `Authorization: <AUTH_TOKEN>`
- HTTP 200 → presensi berhasil → return `true`.
- HTTP 400 → presensi duplikat → `beepDuplicate()` → return `false`.
- HTTP 404 → token tidak ditemukan (siswa tidak ada).
- Error lainnya → `sendDeviceStatus("Failure", ...)`.

**`sendDeviceStatus(status, message)`**  
- `POST /api/collections/devices/records`
- Melaporkan kondisi perangkat ke backend (status: `"Healthy"`, `"Failure"`, `"Debug"`).

**`sendHealthPing(attendanceCount, errorCount)`**  
- Memanggil `sendDeviceStatus` dengan pesan berisi: uptime, jumlah presensi, jumlah error, dan kekuatan sinyal WiFi (RSSI).

**`sendDebugLog(message)`**  
- Alias untuk `sendDeviceStatus("Debug", message)`.

---

## Alur Kerja Sistem (Sequence)

```
[Boot]
  │
  ├─ buzzerInit()
  ├─ nfcInit()          ← Gagal? → loop error forever
  ├─ connectWiFi()
  ├─ authenticateWithEmail() → simpan AUTH_TOKEN
  │                     ← Gagal? → loop error forever
  └─ beepSuccess()

[Loop]
  │
  ├─ [setiap 30 detik] isWiFiConnected() → reconnect jika perlu
  ├─ [setiap 60 detik] sendHealthPing()
  │
  └─ readHCECard()
       │
       ├─ token kosong → lanjut loop
       └─ token ada → sendAttendanceToBackend(token)
             │
             ├─ sukses  → attendanceCount++ → beepSuccess()
             └─ gagal   → errorCount++    → beepError()
```

---

## Menambahkan Fitur Baru

### Menambah endpoint API baru
1. Deklarasikan fungsi di [firmware/backend_api.h](firmware/backend_api.h).
2. Implementasikan di [firmware/backend_api.cpp](firmware/backend_api.cpp) menggunakan pola `HTTPClient` yang sudah ada.
3. Tambahkan URL endpoint di [firmware/config.h](firmware/config.h) dan [firmware/config.cpp](firmware/config.cpp) jika diperlukan.

### Menambah dukungan kartu MIFARE fisik
Implementasikan `readMifareCard()` di [firmware/nfc_reader.cpp](firmware/nfc_reader.cpp) — deklarasinya sudah ada di header dan kunci default MIFARE (`0xFF×6`) sudah didefinisikan di `config.cpp`.

### Mengubah pola buzzer
Edit fungsi `beep*()` di [firmware/buzzer.cpp](firmware/buzzer.cpp). Parameter `buzzerTone(durationMs)` mengontrol durasi nada dalam milidetik.
