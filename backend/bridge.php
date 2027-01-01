<?php
require __DIR__.'/vendor/autoload.php';
require __DIR__.'/config.php';

$pdo = db();
$simpan = $pdo->prepare('INSERT INTO sensor_data (suhu,kelembapan,cahaya,ada_orang,kipas,lampu) VALUES (?,?,?,?,?,?)');
$status = $pdo->prepare('REPLACE INTO status_perangkat (id,status,waktu) VALUES (1,?,NOW())');
$mqtt = new \PhpMqtt\Client\MqttClient(MQTT_SERVER, MQTT_PORT, 'tim1-bridge-'.rand(1000, 9999));
$mqtt->connect();
echo "Bridge jalan, menunggu data...\n";

$mqtt->subscribe(MQTT_TOPIC, function ($topic, $pesan) use ($simpan) {
    $d = json_decode($pesan, true);
    if (!isset($d['suhu'], $d['kelembapan'], $d['lux'], $d['ada_orang'], $d['kipas'], $d['lampu'])) {
        echo "Data ditolak (tidak lengkap)\n"; return;
    }
    // validasi rentang sesuai kemampuan sensor
    if (!is_numeric($d['suhu']) || $d['suhu'] < -40 || $d['suhu'] > 80 ||
        !is_numeric($d['kelembapan']) || $d['kelembapan'] < 0 || $d['kelembapan'] > 100 ||
        !is_numeric($d['lux']) || $d['lux'] < 0) {
        echo "Data ditolak (di luar rentang)\n"; return;
    }
    $simpan->execute([$d['suhu'], $d['kelembapan'], (int)$d['lux'],
        (int)(bool)$d['ada_orang'], (int)(bool)$d['kipas'], (int)(bool)$d['lampu']]);
    echo date('H:i:s')." tersimpan\n";
}, 0);

$mqtt->subscribe('tim1/kelas/status', function ($topic, $pesan) use ($status) {
    if (!in_array($pesan, ['online', 'offline'], true)) return;
    $status->execute([$pesan]);
    echo date('H:i:s')." status $pesan\n";
}, 1);

$mqtt->loop(true);
