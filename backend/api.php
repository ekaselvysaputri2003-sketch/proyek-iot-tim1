<?php
require __DIR__.'/vendor/autoload.php';
require __DIR__.'/config.php';
header('Content-Type: application/json');

function keluar($data, $kode = 200) { http_response_code($kode); echo json_encode($data); exit; }

// autentikasi semua permintaan
if (!hash_equals(API_KEY, $_SERVER['HTTP_X_API_KEY'] ?? '')) keluar(['error' => 'API key salah'], 401);

// POST: kendali aktuator
if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $cmd = json_decode(file_get_contents('php://input'), true)['cmd'] ?? '';
    if (!in_array($cmd, ['AUTO','LAMPU_ON','LAMPU_OFF','KIPAS_ON','KIPAS_OFF'], true))
        keluar(['error' => 'Perintah tidak dikenal'], 400);
    $mqtt = new \PhpMqtt\Client\MqttClient(MQTT_SERVER, MQTT_PORT, 'tim1-api-'.rand(1000, 9999));
    $mqtt->connect();
    $mqtt->publish('tim1/kelas/cmd', $cmd, 0);
    $mqtt->disconnect();
    keluar(['ok' => true, 'cmd' => $cmd]);
}

$pdo = db();
$riwayat = $pdo->query('SELECT * FROM sensor_data ORDER BY id DESC LIMIT 50')->fetchAll(PDO::FETCH_ASSOC);
$nyaman = $pdo->query('SELECT ROUND(100*AVG(suhu BETWEEN 22.8 AND 25.8 AND kelembapan <= 70),1)
    FROM sensor_data WHERE DAYOFWEEK(waktu) BETWEEN 2 AND 7 AND HOUR(waktu) BETWEEN 7 AND 16')->fetchColumn();
$kwh = $pdo->query('SELECT COALESCE(SUM((kipas*50 + lampu*40)*5),0)/3600000
    FROM sensor_data WHERE ada_orang = 0')->fetchColumn();
// perkiraan: tiap data mewakili 5 detik
$menit = $pdo->query('SELECT COALESCE(SUM(kipas OR lampu),0)*5/60
    FROM sensor_data WHERE waktu >= CURDATE()')->fetchColumn();
$status = $pdo->query('SELECT status FROM status_perangkat WHERE id = 1')->fetchColumn();

keluar([
    'riwayat' => $riwayat,
    'status' => $status ?: 'belum diketahui',
    'persen_nyaman' => $nyaman === null ? null : (float)$nyaman,
    'kwh_kosong' => round((float)$kwh, 5),
    'menit_menyala' => round((float)$menit, 1),
]);
