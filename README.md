# 5-Inch Freestyle Quadcopter (6S, Analog FPV) — ESP32-C3 SuperMini

Proyek desain rangkaian dan firmware pengujian ESC untuk **5-inch Freestyle Quadcopter (6S, Analog Video)** yang dimodelkan pada BenchTwin dan dikendalikan menggunakan **ESP32-C3 SuperMini**.

> **Peringatan Keamanan (Safety Warning):** Selalu **lepas seluruh baling-baling (propellers)** sebelum melakukan pengujian *firmware*, kalibrasi ESC, atau menyambungkan baterai LiPo 6S di meja kerja.

---

## Ringkasan Arsitektur

Sistem ini menggabungkan arsitektur FPV quadcopter 5-inci (F722 Flight Controller, 4-in-1 45A ESC, ExpressLRS 2.4 GHz, VTX Analog 5.8 GHz) dengan modul **ESP32-C3 SuperMini** sebagai generator sinyal PWM 50Hz (`1000–2000 us`) untuk pengujian dan penggerak 4 motor brushless.

### Spesifikasi Komponen

| Komponen | Spesifikasi | Jumlah |
| :--- | :--- | :---: |
| Mikrokontroler | ESP32-C3 SuperMini | 1 |
| Flight Controller | F722 FC | 1 |
| ESC | 4-in-1 ESC 45A | 1 |
| Motor | 2207 1950KV Brushless | 4 |
| Baterai | LiPo 6S (Konektor XT60) | 1 |
| Receiver (RX) | ExpressLRS 2.4 GHz | 1 |
| Kamera FPV | Analog FPV Camera (19 mm) | 1 |
| Video Transmitter (VTX) | 5.8 GHz Analog VTX (SmartAudio) | 1 |
| Antena VTX | 5.8 GHz RHCP | 1 |
| Buzzer | Lost-model Buzzer 5V | 1 |

---

## Daftar Pengkabelan (Wiring List)

Total terdapat **30 jalur koneksi** yang telah diverifikasi bebas error pada skematik:

| # | Dari (From) | Ke (To) | Keterangan |
| :---: | :--- | :--- | :--- |
| 1 | LiPo 1 `BAT+` | ESC 1 `BAT+` | Daya utama 6S (+) |
| 2 | LiPo 1 `BAT-` | ESC 1 `BAT-` | Daya utama 6S (-) |
| 3 | ESC 1 `M1` | Motor 1 `MOT` | Fasa Motor 1 |
| 4 | ESC 1 `S1` | FC1 `M1` | Sinyal ESC 1 |
| 5 | ESC 1 `M2` | Motor 2 `MOT` | Fasa Motor 2 |
| 6 | ESC 1 `S2` | FC1 `M2` | Sinyal ESC 2 |
| 7 | ESC 1 `M3` | Motor 3 `MOT` | Fasa Motor 3 |
| 8 | ESC 1 `S3` | FC1 `M3` | Sinyal ESC 3 |
| 9 | ESC 1 `M4` | Motor 4 `MOT` | Fasa Motor 4 |
| 10 | ESC 1 `S4` | FC1 `M4` | Sinyal ESC 4 |
| 11 | FC1 `VBAT` | ESC 1 `BAT+#H` | Sensor tegangan \& suplai FC |
| 12 | FC1 `GND` | ESC 1 `GND` | Ground bersama |
| 13 | RX1 `5V` | FC1 `5V#R` | Daya Receiver 5V |
| 14 | RX1 `GND` | FC1 `GND#R` | Ground Receiver |
| 15 | RX1 `TX` | FC1 `RX` | UART Receiver (ELRS) |
| 16 | Cam 1 `5V` | FC1 `5V#C` | Daya Kamera FPV |
| 17 | Cam 1 `GND` | FC1 `GND#C` | Ground Kamera FPV |
| 18 | Cam 1 `VID` | FC1 `CAM` | Sinyal Video In (OSD) |
| 19 | VTX 1 `VIN` | FC1 `9V` | Daya VTX (BEC 9V) |
| 20 | VTX 1 `GND` | FC1 `GND#V` | Ground VTX |
| 21 | VTX 1 `VID` | FC1 `VTX` | Sinyal Video Out (OSD) |
| 22 | VTX 1 `SA` | FC1 `SA` | Kontrol SmartAudio |
| 23 | VTX 1 `ANT` | Ant 1 `ANT` | Antena 5.8 GHz RHCP |
| 24 | Buzzer 1 `BZ+` | FC1 `BZ+` | Buzzer (+) |
| 25 | Buzzer 1 `BZ-` | FC1 `BZ-` | Buzzer (-) |
| 26 | Board 1 `IO1` | Motor 1 `MOT` | Sinyal PWM Motor 1 (Simulasi) |
| 27 | Board 1 `IO2` | Motor 2 `MOT` | Sinyal PWM Motor 2 (Simulasi) |
| 28 | Board 1 `IO3` | Motor 3 `MOT` | Sinyal PWM Motor 3 (Simulasi) |
| 29 | Board 1 `IO4` | Motor 4 `MOT` | Sinyal PWM Motor 4 (Simulasi) |
| 30 | Board 1 `GND` | ESC 1 `GND` | Ground Referensi ESP32-C3 |

> **Catatan Implementasi Fisik:** Pada *hardware* nyata, pin `IO1`–`IO4` ESP32-C3 harus dihubungkan ke pad **Signal (`S1`–`S4`)** pada ESC 4-in-1 (bukan langsung ke kabel fasa motor brushless).

---

## Cara Menggunakan

1. Buka file `esp32c3_quad_esc_controller.ino` menggunakan **Arduino IDE**.
2. Pilih board: **ESP32C3 Dev Module** (pastikan *ESP32 Board Package* oleh Espressif sudah terpasang).
3. Aktifkan opsi **USB CDC On Boot: Enabled** agar output Serial Monitor terbaca melalui USB.
4. Unggah (*Upload*) kode ke ESP32-C3 SuperMini.
5. Buka **Serial Monitor** pada baudrate `115200` untuk memantau status *arming* ESC.

## 
