# Ekstensi Probe PING/PONG MQTT + UDP

Lihat juga: [Protokol Dasar MQTT + UDP](mqtt-udp.md)

Ekstensi ini menambahkan mekanisme verifikasi dua arah (PING/PONG) yang
terautentikasi pada kanal audio UDP agar perangkat segera mendeteksi jika jalur
UDP terblokir firewall atau jaringan tidak stabil meskipun koneksi MQTT masih
tersambung.

## 1. Negosiasi Kapabilitas

Kedua pihak (perangkat dan server) wajib menyertakan `features.udp_probe: true`
pada pesan `hello` agar probe aktif pada sesi tersebut. Jika salah satu pihak
tidak menyertakannya atau bernilai `false`, sesi berjalan pada mode kompatibel
lama (`LEGACY_UNVERIFIED`) tanpa pengiriman paket probe.

## 2. Format Paket UDP Probe (32 Byte)

Paket probe menggunakan datagram tetap 32 byte (16 byte header + 16 byte tag
autentikasi HMAC-SHA256) dengan urutan byte jaringan (big-endian):

| Offset | Ukuran | Bidang | Keterangan |
|---|---|---|---|
| 0 | 1 | `type` | `0x02` untuk PING, `0x03` untuk PONG |
| 1 | 1 | `flags` | Harus `0` |
| 2 | 2 | `payload_len` | Harus `16` |
| 4 | 4 | `ssrc` | Byte `[4:8]` dari `udp.nonce` |
| 8 | 4 | `reserved` | Empat byte nol |
| 12 | 4 | `probe_seq` | Nomor urut probe mulai dari `1` |
| 16 | 16 | `auth_tag` | 16 byte pertama dari `HMAC-SHA256(udp.key, header[0:16])` |

Paket audio normal (`type = 0x01`) tetap menggunakan enkripsi AES-CTR seperti
sebelumnya dan tidak tercampur dengan nomor urut paket probe.

## 3. Jadwal Ulang dan Pemeriksaan Berkala

- Saat kanal UDP dibuka, perangkat mengirim PING pertama secara asinkron tanpa
  menahan aliran audio kata pemicu atau percakapan.
- Jika PONG belum diterima, pengiriman ulang dilakukan pada detik ke-1 dan ke-3,
  dengan batas akhir ronde 5 detik (`udp_probe_timeout`).
- Setelah ronde berhasil, pemeriksaan berkala dijadwalkan ulang setiap 15 detik
  ditambah jitter acak 0 hingga 1,5 detik menggunakan `esp_timer` satu tembakan
  tanpa membuat tugas FreeRTOS tambahan (hemat RAM dan ramah stabilitas Wi-Fi).
- Setiap PONG valid mencatat metrik latensi ke log serial:
  `UDP RTT: <nilai> ms`.

Sumber implementasi: [main/protocols/udp_probe.h](../main/protocols/udp_probe.h)
dan [main/protocols/mqtt_protocol.cc](../main/protocols/mqtt_protocol.cc).
