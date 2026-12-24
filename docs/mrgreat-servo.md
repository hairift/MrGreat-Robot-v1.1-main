# Panduan Servo dan Tombol Mr Great

Dokumen ini menjelaskan konfigurasi servo, tombol manual, dan aturan gerakan pada robot Mr Great.

## Pin Servo

| Aktuator | GPIO | Fungsi | Catatan |
|---|---|---|---|
| Kepala | `GPIO17` | Gerakan kiri dan kanan | Tidak dipakai untuk angguk naik turun |
| Tangan kanan | `GPIO38` | Gerakan tangan kanan | Tidak boleh tertukar dengan tangan kiri |
| Tangan kiri | `GPIO39` | Gerakan tangan kiri | Arah servo sudah disesuaikan di firmware |

Semua servo diberi daya dari jalur 5V yang stabil. Ground servo wajib tersambung dengan ground ESP32-S3 agar sinyal PWM terbaca benar.

## Tombol Manual

Tombol tactile 4 kaki dipasang sebagai tombol manual aplikasi, bukan tombol BOOT download mode.

| Kaki tombol | Koneksi |
|---|---|
| Sisi pertama | `GPIO1` |
| Sisi seberang | GND |

Firmware memakai pull-up internal, sehingga tombol aktif saat ditekan ke GND. Pada tactile 4 kaki, dua kaki pada satu sisi biasanya sudah tersambung permanen. Jangan memakai `kiri atas` + `kiri bawah` atau `kanan atas` + `kanan bawah` jika keduanya satu rail. Gunakan dua kaki yang berbeda sisi, misalnya `kiri atas` + `kanan atas`, `kiri bawah` + `kanan bawah`, atau diagonal. Cek continuity dengan multimeter agar `GPIO1` hanya tersambung ke GND saat tombol ditekan.

## Kecepatan Servo

Setiap 20 ms pengendali menghitung posisi pada kurva minimum jerk. Untuk emosi, sapaan dan gerakan saat berbicara, [rumus Robot-ML](https://github.com/hairift/Robot-ML/blob/b3fbaea/Muhammad-Arif-Triyana/mrgreat/gerak.py) memakai jarak sudut terbesar dari tiga servo. Durasi mengikuti nilai terpanjang antara waktu pose, prediksi model dan batas kecepatan puncak kurva 320°/detik. Hasilnya dibulatkan ke atas ke kelipatan 20 ms. Tiga koefisien tersimpan di firmware sehingga robot tidak perlu menjalankan Python atau PPO.

Perintah manual tetap memakai batas laju rata-rata sebelumnya. Contohnya, perpindahan 120° dengan permintaan 200 ms memerlukan 720 ms pada gestur otomatis dan 380 ms pada perintah manual, sebelum jeda antarsaluran. Tiap lengan aktif menambah jeda 60 ms dan tetap di posisi awal selama menunggu.

Setelah flash, periksa pose netral, picu ekspresi senang, lalu ucapkan `angkat tangan kanan` saat robot bergerak. Pastikan perintah menyela gestur, sisi lengan benar dan bahu tidak bergesekan. Uji kembali saat audio diputar dan periksa log untuk mendeteksi restart.

## Perintah Servo

Perintah yang didukung:

- `hidupkan servo`
- `matikan servo`
- `reset posisi`
- `lihat kanan`
- `lihat kiri`
- `lihat depan`
- `angkat tangan kanan`
- `angkat tangan kiri`
- `turunkan tangan kanan`
- `turunkan tangan kiri`
- `lambaikan tangan kanan`
- `lambaikan tangan kiri`
- `angkat kedua tangan`
- `salam`
- `hormat`
- `tepuk tangan`
- `menari`

## Aturan Gerakan

- Jika pengguna meminta tangan kanan, hanya tangan kanan yang bergerak.
- Jika pengguna meminta tangan kiri, hanya tangan kiri yang bergerak.
- Gerakan emosi otomatis tidak boleh mengambil alih saat ada perintah manual yang sedang berjalan.
- Setelah gerakan manual selesai, posisi robot kembali aman tanpa menggerakkan seluruh badan secara tidak perlu.

## Alat MCP Servo

Firmware mendaftarkan alat MCP berikut:

```text
self.servo.power
self.servo.action
```

Gunakan `self.servo.power` untuk mengaktifkan atau mematikan servo. Gunakan `self.servo.action` untuk menjalankan aksi seperti lambaian, salam, hormat, atau reset.

## Build dan Uji

```powershell
cd D:\Riri-Boneka-V0.1\MrGreat-Robot-v1.1-main
idf.py build
idf.py -p COM3 flash
idf.py -p COM3 monitor
```

Pastikan setelah boot tidak ada log panic, brownout, atau reboot loop. Jika servo bergerak tidak stabil, periksa catu daya 5V dan ground bersama terlebih dahulu.
