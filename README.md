# Proyek IoT - Tim 1
## Kenyamanan dan Energi Ruang Kelas

## Masalah dan Solusi
Ruang kelas bisa terasa kurang nyaman, dan lampu atau kipas/AC tetap menyala saat kosong.
Sistem ini memantau suhu, kelembapan, cahaya, dan gerakan, lalu mengendalikan lampu dan kipas secara otomatis atau dari dashboard.

## Arsitektur
```mermaid
flowchart LR
  E[ESP32 Wokwi] <-->|MQTT| B[Broker HiveMQ]
  B --> P[bridge.php] --> D[(MySQL)]
  D --> A[api.php] <--> W[Dashboard]
  A -->|perintah| B
```

## Anggota dan Peran
- Eka Selvy Saputri (2410020045): Backend, Dashboard dan Analitik
- Desy Puspita Sari (2510020137): Dokumentasi dan Manajemen Proyek
- Hairi Habibi (2410020008): Perangkat

## Simulasi
https://wokwi.com/projects/484980470781812737

## Cara Menjalankan
1. Salin proyek ke `laragon/www/proyek-iot-tim1`, lalu Start All.
2. Jalankan `database/schema.sql`, lalu `database/update.sql`.
3. Salin `backend/config.example.php` menjadi `config.php`, tentukan `API_KEY`.
4. Di folder `backend`: `composer install`, lalu `php bridge.php`.
5. Jalankan simulasi Wokwi.
6. Buka `http://localhost/proyek-iot-tim1/dashboard/`, masukkan API key.

## Topik MQTT (broker.hivemq.com:1883)
- `tim1/kelas/data`: data sensor (JSON), tiap 5 detik
- `tim1/kelas/cmd`: perintah `LAMPU_ON`, `LAMPU_OFF`, `KIPAS_ON`, `KIPAS_OFF`, `AUTO`
- `tim1/kelas/status`: `online` / `offline` (LWT)

## Endpoint API
Semua permintaan memakai header `X-API-Key`.
- `GET backend/api.php`: riwayat data, status perangkat, dan KPI
- `POST backend/api.php`: kirim perintah, contoh `{"cmd":"LAMPU_ON"}`

## KPI
1. Persentase jam kuliah nyaman (22,8-25,8 C dan kelembapan maksimal 70%, Senin-Sabtu 07.00-17.00)
2. Energi saat ruangan kosong (asumsi kipas 50 W, lampu 40 W)
3. Durasi kipas atau lampu menyala per hari
