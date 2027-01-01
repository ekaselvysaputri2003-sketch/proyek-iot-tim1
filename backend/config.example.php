<?php
date_default_timezone_set('Asia/Makassar');
const DB_HOST = '127.0.0.1';
const DB_NAME = 'iot_kelas';
const DB_USER = 'root';
const DB_PASS = '';
const MQTT_SERVER = 'broker.hivemq.com';
const MQTT_PORT = 1883;
const MQTT_TOPIC = 'tim1/kelas/data';
const API_KEY = '****';

function db() {
    $pdo = new PDO('mysql:host='.DB_HOST.';dbname='.DB_NAME, DB_USER, DB_PASS,
        [PDO::ATTR_ERRMODE => PDO::ERRMODE_EXCEPTION]);
    $pdo->exec("SET time_zone = '+08:00'");
    return $pdo;
}