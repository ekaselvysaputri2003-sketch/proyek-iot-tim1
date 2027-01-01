# Pengujian Tim 1
Tanggal: 1 Januari 2027

| No | Jenis | Skenario | Hasil diharapkan | Status |
|---|---|---|---|---|
| 1 | Unit | Ada gerakan, suhu 30 C | Kipas nyala | Lulus |
| 2 | Unit | Ada gerakan, cahaya di bawah 200 lux | Lampu nyala | Lulus |
| 3 | Unit | Tidak ada gerakan lebih dari 30 detik simulasi | Lampu dan kipas mati | Lulus |
| 4 | Unit | Sambungan data DHT22 dilepas | Program tetap jalan, kipas mati, data ditolak | Lulus |
| 5 | Integrasi | ESP32 mengirim data lewat MQTT | Tersimpan di MySQL | Lulus |
| 6 | Integrasi | Data baru masuk database | Tampil di dashboard | Lulus |
| 7 | Sistem | Klik Nyalakan lampu di dashboard | LED Wokwi menyala | Lulus |
| 8 | Keandalan | Simulasi dihentikan lalu dijalankan lagi | Status offline lalu online | Lulus |
| 9 | Keandalan | Kirim suhu 200 lewat MQTTX | Data ditolak bridge | Lulus |
| 10 | Keamanan | Login dengan password salah | Akses ditolak | Lulus |
| 11 | Keamanan | Buka api.php tanpa API key | Data tidak ditampilkan | Lulus |
| 12 | Keamanan | Cek isi repositori | Tidak ada config.php atau password asli | Lulus |
