CREATE DATABASE IF NOT EXISTS iot_kelas;
USE iot_kelas;
CREATE TABLE IF NOT EXISTS sensor_data (
  id INT AUTO_INCREMENT PRIMARY KEY,
  suhu FLOAT, kelembapan FLOAT, cahaya INT,
  ada_orang TINYINT(1), kipas TINYINT(1), lampu TINYINT(1),
  waktu TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);