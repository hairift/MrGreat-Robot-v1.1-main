# Firmware Mr Great Robot ESP32-S3

Firmware asisten suara bahasa Indonesia untuk robot mini **Mr Great** berbasis
ESP32-S3 karya **Muhammad Arif Triyana** (Universitas Catur Insan Cendekia, Cirebon).
Fokusnya adalah pengetahuan kampus UCIC dan Kota Cirebon, pencarian web,
pemutar musik, layar OLED dengan emoji kustom 64 piksel, portal konfigurasi Wi-Fi
Light/Dark, serta servo kepala dan tangan yang bergerak mengikuti emosi maupun
perintah suara pengguna.

**Versi V1.1 (Basis Hulu v2.6.0).** Seluruh pembaruan arsitektur hulu terbaru
(`xiaozhi-esp32` v2.6.0, MCP 2026, `esp-wifi-connect` 4.0.0 dengan portal
pengaturan lanjutan, MQTT/UDP probe, dan OTA) telah diselaraskan tanpa
menghilangkan satu pun kustomisasi Mr Great.

## Poster

<div align="center">
  <img src="docs/mrgreat/MrGreat_Poster_V0.1.png" width="420" alt="Poster Mr Great Robot">
</div>

## Arsitektur Sistem MCP

<div align="center">
  <img src="docs/mrgreat/mrgreat-architecture.png" width="760" alt="Diagram Arsitektur MCP Mr Great Robot">
</div>

## Portal Konfigurasi Wi-Fi (Mode Terang & Gelap)

Saat masuk mode konfigurasi hotspot (`MrGreat-XXXX`), perangkat menyajikan portal
konfigurasi offline bertema identitas UCIC dengan tombol ganti tema Terang/Gelap,
pilihan bahasa Indonesia/Inggris, serta tab **Lanjutan** (`esp-wifi-connect` 4.0.0).

<div align="center">

| Mode Terang (Light) | Mode Gelap (Dark) |
|:---:|:---:|
| <img src="docs/mrgreat/portal-wifi-light.png" width="320" alt="Portal Wi-Fi Mr Great Mode Terang"> | <img src="docs/mrgreat/portal-wifi-dark.png" width="320" alt="Portal Wi-Fi Mr Great Mode Gelap"> |

</div>

## Pratinjau Perangkat

<div align="center">

| | |
|:---:|:---:|
| <img src="docs/mrgreat/mrgreatrobot%20(1).jpeg" width="330" alt="Mr Great Robot 1"> | <img src="docs/mrgreat/mrgreatrobot%20(2).jpeg" width="330" alt="Mr Great Robot 2"> |
| <img src="docs/mrgreat/mrgreatrobot%20(3).jpeg" width="330" alt="Mr Great Robot 3"> | <img src="docs/mrgreat/mrgreatrobot%20(4).jpeg" width="330" alt="Mr Great Robot 4"> |
| <img src="docs/mrgreat/mrgreatrobot%20(5).jpeg" width="330" alt="Mr Great Robot 5"> | <img src="docs/mrgreat/mrgreatrobot%20(6).jpeg" width="330" alt="Mr Great Robot 6"> |
| <img src="docs/mrgreat/mrgreatrobot%20(7).jpeg" width="330" alt="Mr Great Robot 7"> | |

</div>

## Fitur Utama

- **Kata bangun lokal** `hai hai` dengan rekaman audio respons bahasa Indonesia kustom.
- **Audio I2S penuh**: mikrofon INMP441 dan amplifier MAX98357.
- **Layar OLED I2C 0,96 inci** dengan ekspresi wajah emoji kustom 64 piksel di `components/mrgreat_emoji/` (termasuk saat mode konfigurasi Wi-Fi, jaringan, dan status sistem).
- **Servo kepala, tangan kanan, dan tangan kiri** dengan kontrol suara, emosi otomatis, dan MCP.
- **Stabilitas Wi-Fi & Audio**: tugas servo dipin ke **Core 1** dengan prioritas rendah dan interpolasi FPU `float` (ditambah peredaman riak arus servo serta peningkatan buffer TX Wi-Fi & UDP LwIP) agar suara TTS tidak putus-putus pada jaringan kurang stabil.
- **Perbaikan prioritas servo**: batas waktu penahanan pose manual (`MANUAL_POSE_HOLD_MS = 6000 ms`), jendela anti-duplikat yang selaras, dan penghapusan bendera penahan emosi di lapisan aplikasi.
- **Tombol taktil empat kaki** di `GPIO1` sebagai tombol manual.
- **Pemutar musik** lewat server YouTube dengan nada tunggu otomatis.
- **Basis data kampus UCIC & Kota Cirebon** lokal di firmware + dukungan server RAG dan pencarian web. Data biaya kuliah yang fluktuatif diarahkan langsung ke PMB UCIC (`https://pmb.cic.ac.id` / WhatsApp `0812 1670 0519`).
- **Portal konfigurasi Wi-Fi kustom** (`components/esp-wifi-connect/`) lengkap dengan logo Mr Great, mode Terang/Gelap, dan pengaturan lanjutan.
- **Bahasa firmware** dibatasi ke **Indonesia (`id-ID`)** dan **Inggris (`en-US`)** agar partisi aset tetap ringan.

## Prioritas Jawaban AI

1. Data kampus UCIC dan Kota Cirebon di `main/campus_data.cc`.
2. Server RAG Mr Great bila `CONFIG_MRGREAT_SERVER_URL` diisi.
3. Pencarian web di `main/web_search.cc` untuk data terkini.
4. Pengetahuan bawaan model untuk pertanyaan umum.

## Pin Perangkat

| Komponen | Koneksi ESP32-S3 |
|---|---|
| OLED SDA | `GPIO10` |
| OLED SCL | `GPIO9` |
| INMP441 WS | `GPIO4` |
| INMP441 SCK | `GPIO5` |
| INMP441 SD | `GPIO6` |
| MAX98357 DIN | `GPIO7` |
| MAX98357 BCLK | `GPIO15` |
| MAX98357 LRC | `GPIO16` |
| Servo kepala | `GPIO17` |
| Servo tangan kanan | `GPIO38` |
| Servo tangan kiri | `GPIO39` |
| Tombol manual | `GPIO1` ke GND |
| Pembacaan baterai | `GPIO2` lewat pembagi tegangan |
| USB native D- | `GPIO19` |
| USB native D+ | `GPIO20` |

## Catatan Tombol Manual

Tombol memakai `GPIO1` ke GND dengan pull-up internal. Pada tactile empat kaki,
pilih dua kaki yang berbeda sisi (satu kaki kiri dan satu kaki kanan atau
diagonal). Jangan memakai dua kaki yang tersambung permanen di sisi yang sama.

Tombol ini bukan tombol BOOT untuk mode download. Untuk masuk mode download,
tahan tombol BOOT di `GPIO0` saat reset.

## Catatan Baterai

Pembagi tegangan yang dipakai:

- resistor atas `100 kOhm` dari titik baterai ke node ADC
- resistor bawah `100 kOhm` dari node ADC ke GND
- kapasitor `100 nF` dari node ADC ke GND
- node ADC masuk ke `GPIO2`

Titik atas pembagi harus diambil dari sisi baterai atau keluaran TP4056, bukan
dari keluaran boost 5V MT3608. Pembacaan ADC dihentikan sementara saat servo
bergerak agar riak arus SG90 tidak membuat pembacaan jatuh palsu.

## Catatan USB Type-C

Pin `V` dan `G` pada USB breakout dipakai untuk jalur charging ke TP4056. Untuk
memakai USB data native, sambungkan `D+` ke `GPIO20`, `D-` ke `GPIO19`, dan
pastikan ground USB satu jalur dengan ground sistem.

## Build, Flash, dan Monitor

```powershell
$env:IDF_TOOLS_PATH = "C:\Espressif"
& "C:\Users\riana\esp-idf-v6.0.2\export.ps1"
cd "D:\ESP_32_Project\MrGreat-Robot-v1.1-main"
idf.py set-target esp32s3
idf.py build
idf.py -p COM3 flash monitor
```

Bila flash serial kurang stabil, turunkan baud rate:

```powershell
idf.py -p COM3 -b 115200 flash
```

Atau flash langsung berkas firmware gabungan (`.bin` tunggal) dari halaman
**GitHub Releases**:

```powershell
python -m esptool --chip esp32s3 -p COM3 -b 460800 write_flash 0x0 mrgreat-v1.1-esp32s3-merged.bin
```

## Dokumentasi Terkait

- [Panduan servo dan tombol](docs/mrgreat-servo.md)
- [Pemutar musik](docs/mrgreat-music.md)
- [RAG data kampus dan Cirebon](docs/mrgreat-rag.md)
- [Server Mr Great](docs/mrgreat-server.md)
- [Build dan pemecahan masalah](docs/mrgreat-build.md)
- [Lampu indikator](docs/mrgreat-led.md)
- [Layar dan emoji kustom](docs/mrgreat-display.md)
- [Jalur audio dan perbaikan suara mendem](docs/mrgreat-audio.md)
- [Pembaruan OTA dan aktivasi](docs/ota.md)
- [Uji probe MQTT dan UDP](docs/mqtt-udp-probe.md)
- [Konfigurasi BluFi](docs/blufi.md)
- [Campus RAG Server](docs/campus-rag-server.md)
- [Panduan gaya kode](docs/code_style.md)
- [Panduan papan kustom](docs/custom-board.md)
- [Protokol MCP](docs/mcp-protocol.md)
- [Penggunaan MCP](docs/mcp-usage.md)
- [Protokol MQTT dan UDP](docs/mqtt-udp.md)
- [Daftar validasi perangkat keras](docs/production-hardware-checklist.md)
- [Protokol WebSocket](docs/websocket.md)

## Versi

Proyek ini adalah **V1.1**. Baris berikut muncul paling awal di monitor:

```text
I main: Mr Great Robot V1.1
```

Angka `App version` (`2.6.0`) yang muncul tepat sesudahnya adalah versi basis
firmware hulu dan sengaja dipertahankan agar server OTA tidak menimpa firmware
kustom Mr Great dengan firmware hulu standar.

## Catatan Rilis

Berkas di `managed_components/` adalah dependensi pihak ketiga. Emoji kustom
ditempatkan di `components/mrgreat_emoji/` dan portal Wi-Fi kustom ditempatkan
di `components/esp-wifi-connect/` agar tetap aman saat komponen hulu diperbarui.

## Lisensi & Atribusi

**Hak Cipta © 2026 Muhammad Arif Triyana (Universitas Catur Insan Cendekia, Cirebon).**

Seluruh hak cipta atas modifikasi, perangkat keras, aset visual, audio, dan
dokumentasi **Mr Great Robot** dilindungi di bawah lisensi hak milik — **bukan
perangkat lunak sumber terbuka**. Lihat [LICENSE](LICENSE) untuk ketentuan lengkap
serta [NOTICE](NOTICE) untuk atribusi komponen pihak ketiga dan proyek hulu.
