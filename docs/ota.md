# Konfigurasi OTA, Aktivasi, dan Pembaruan Firmware

Endpoint OTA menyediakan pengaturan koneksi, informasi aktivasi perangkat, dan
tautan pembaruan firmware opsional. Dokumen ini merangkum antarmuka HTTP antara
perangkat ESP32-S3 dan layanan OTA.

## 1. Endpoint dan Alur Awal

`{OTA_URL}` mewakili URL lengkap layanan OTA. Gunakan satu garis miring sebelum `activate`.

| Contoh Endpoint | Fungsi |
|---|---|
| `POST {OTA_URL}` | Meminta konfigurasi koneksi dan informasi versi firmware. |
| `POST {OTA_URL}/activate` | Memeriksa dan menyelesaikan aktivasi perangkat. |
| `GET {OTA_URL}` (opsional) | Pemeriksaan kesehatan layanan. |

Firmware menggunakan nilai `wifi.ota_url` yang tersimpan di NVS (dapat diatur
lewat Captive Portal Wi-Fi tab Lanjutan) bila valid; jika kosong, firmware
memakai `CONFIG_OTA_URL`.

```mermaid
sequenceDiagram
    participant D as Perangkat
    participant O as Layanan OTA
    D->>O: POST OTA (identitas, versi firmware, kapabilitas protokol)
    O->>D: Pengaturan koneksi, firmware, aktivasi opsional
    opt Pembaruan firmware tersedia
        D->>O: GET URL firmware
        D->>D: Tulis ke partisi tidak aktif lalu reboot
    end
    opt Aktivasi diperlukan
        D->>D: Tampilkan dan ucapkan kode aktivasi
        loop Hingga terikat atau batas percobaan habis
            D->>O: POST activate
            O->>D: 202 menunggu / 200 berhasil terikat
        end
        D->>O: POST OTA ulang
        O->>D: Konfigurasi terbaru
    end
    D->>D: Inisialisasi koneksi MQTT atau WebSocket
```

> **Catatan versi proyek:** `App version` pada payload OTA dibiarkan mengikuti
> versi basis hulu (`2.6.0`) agar server OTA tidak keliru menimpa firmware
> kustom dengan firmware standar hulu.

## 2. Header dan Kapabilitas Protokol

| Header | Nilai |
|---|---|
| `Device-Id` | Alamat MAC perangkat (enam pasang heksadesimal dipisah titik dua). |
| `Client-Id` | UUID v4 persisten perangkat (tersimpan di NVS). |
| `User-Agent` | `BOARD_NAME/versi-firmware`. |
| `Accept-Language` | Kode bahasa aktif, misalnya `id-ID` atau `en-US`. |
| `Content-Type` | `application/json`. |
| `Activation-Version` | `1` tanpa nomor seri eFuse, atau `2` dengan pembuktian HMAC-SHA256. |

Peta kapabilitas `protocol.features` dikirim pada permintaan OTA maupun pesan
`hello`:

| Fitur | Arti |
|---|---|
| `mcp` | Dukungan alat MCP perangkat (termasuk RAG kampus, pencarian web, musik, dan kendali perangkat keras). |
| `mcp_20260728` | Dukungan revisi MCP 2026-07-28 dengan metadata per permintaan. |
| `udp_probe` | Dukungan probe PING/PONG UDP terautentikasi untuk mendeteksi kanal audio terblokir. |
| `aec` | Status peredam gema sisi server. |
| `glyph_push` | Ketersediaan sumber daya glyph push. |

## 3. Respons Konfigurasi dan Aktivasi

- Kehadiran objek `mqtt` memilih protokol MQTT+UDP; ketiadaannya memilih
  `websocket`. Kredensial (`endpoint`, `client_id`, `username`, `password`,
  `publish_topic`) disimpan ke NVS agar tetap dapat dipakai ulang saat
  rekoneksi.
- Status HTTP `202` pada `/activate` menandakan perangkat masih menunggu ikatan
  dari konsol layanan; status `200` menandakan aktivasi selesai dan firmware
  segera memanggil OTA ulang untuk mengambil konfigurasi aktif.

## 4. Pembaruan Firmware dan Penanganan Galat

- Pembaruan firmware memeriksa kecocokan board, chip (`esp32s3`), ukuran flash
  (16 MB), dan partisi OTA tidak aktif (`ota_0` / `ota_1`), lalu melakukan
  validasi gambar ESP-IDF sebelum reboot.
- Pemeriksaan versi awal mengizinkan hingga 10 kali percobaan ulang dengan jeda
  eksponensial mulai 10 detik. Jika gagal seluruhnya, firmware mencoba memakai
  kredensial MQTT terakhir yang tersimpan di NVS.

Sumber implementasi: [main/ota.cc](../main/ota.cc),
[main/application.cc](../main/application.cc), dan
[main/boards/common/board.cc](../main/boards/common/board.cc).
