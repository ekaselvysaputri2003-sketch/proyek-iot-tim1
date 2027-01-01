USE iot_kelas;
ALTER TABLE sensor_data ADD INDEX idx_waktu (waktu);
CREATE TABLE IF NOT EXISTS status_perangkat (
  id TINYINT PRIMARY KEY,
  status VARCHAR(10) NOT NULL,
  waktu TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
