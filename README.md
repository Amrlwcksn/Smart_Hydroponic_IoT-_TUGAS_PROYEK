# Smart Hydroponic IoT System

Proyek ini adalah sistem monitoring dan kontrol hidroponik pintar berbasis ESP32 yang terhubung dengan platform Blynk. Sistem ini dirancang untuk memantau parameter lingkungan tanaman secara real-time dan memberikan kontrol manual terhadap pompa air.

## Penulis dan Tujuan Proyek

Proyek ini dibuat oleh:
*   **Nama**: Ahmad Amirul Wicaksono
*   **NPM**: 24340013
*   **Program Studi**: Pendidikan Teknologi Informasi

Proyek ini disusun untuk memenuhi tugas proyek mata kuliah **Internet of Things (IoT)**, 
PROGRAM STUDI PENDIDIKAN TEKNOLOGI INFORMASI
FAKULTAS PENDIDIKAN MATEMATIKA, ILMU PENGETAHUAN
ALAM DAN TEKNOLOGI INFORMASI
UNIVERSITAS PGRI SEMARANG
Semester Gasal Tahun 2025/2026.

Meskipun proyek ini dibuat untuk keperluan akademik, kode ini bersifat terbuka bagi siapa saja yang ingin melakukan eksperimen atau pengembangan lebih lanjut.

## Fitur Monitoring dan Kontrol

Sistem ini memiliki fitur utama sebagai berikut:
1.  **Monitoring Suhu dan Kelembapan**: Menggunakan sensor DHT22.
2.  **Monitoring Level Air**: Menggunakan sensor Ultrasonic HC-SR04.
3.  **Monitoring Intensitas Cahaya**: Menggunakan modul LDR.
4.  **Monitoring pH Air**: Simulasi menggunakan potensiometer.
5.  **Kontrol Pompa Air**: Kontrol manual relay melalui aplikasi Blynk.

## Skema Pengkabelan (Wiring Diagram)

Hubungkan komponen ke ESP32 sesuai dengan daftar berikut:

### 1. Sensor DHT22 (Suhu & Kelembapan)
*   VCC -> 3.3V
*   GND -> GND
*   Data -> GPIO 15

### 2. Sensor Ultrasonic HC-SR04 (Level Air)
*   VCC -> 3.3V
*   GND -> GND
*   TRIG -> GPIO 5
*   ECHO -> GPIO 18

### 3. Modul LDR (Intensitas Cahaya)
*   VCC -> 3.3V
*   GND -> GND
*   AO -> GPIO 34

### 4. Potensiometer (Simulasi pH Air)
*   VCC -> 3.3V
*   GND -> GND
*   SIG -> GPIO 35

### 5. Modul Relay (Pompa Air)
*   VCC -> 3.3V
*   GND -> GND
*   IN -> GPIO 23

## Persiapan Blynk

Sebelum menjalankan kode, Anda perlu menyiapkan dashboard di Blynk (Web atau Mobile):

### 1. Buat Template Baru
Berikan nama template (misal: "Smart Hydroponic") dan pilih device ESP32.

### 2. Konfigurasi Datastreams
Buat Datastreams berikut sesuai dengan pin virtual yang digunakan dalam kode:

| Nama Datastream | Pin Virtual | Tipe Data | Keterangan |
| :--- | :--- | :--- | :--- |
| Temperature | V0 | Double/Float | Monitoring Suhu |
| Humidity | V1 | Double/Float | Monitoring Kelembapan |
| Water Level | V2 | Double/Float | Monitoring Jarak (cm) |
| Light Intensity | V3 | Integer | Monitoring Cahaya |
| pH Value | V4 | Double/Float | Monitoring pH (0-14) |
| Water Pump | V5 | Integer (0-1) | Kontrol Relay (Switch) |

### 3. Buat Dashboard Visual
Tambahkan widget Gauge atau Label untuk V0-V4, dan widget Button untuk V5.

## Cara Menjalankan Kode

1.  Buka folder `sketch_jan9a` menggunakan Arduino IDE atau VS Code (dengan ekstensi PlatformIO).
2.  Pastikan Anda telah menginstal pustaka berikut melalui Library Manager:
    *   **Blynk** (oleh Volodymyr Shymanskyy)
    *   **DHT sensor library** (oleh Adafruit)
    *   **Adafruit Unified Sensor** (oleh Adafruit)
3.  Buka file `sketch_jan9a.ino`.
4.  Perbarui konfigurasi Blynk pada baris berikut dengan informasi dari Template Blynk Anda:
    ```cpp
    #define BLYNK_TEMPLATE_ID   "Isi_Template_ID_Anda"
    #define BLYNK_TEMPLATE_NAME "Isi_Nama_Template_Anda"
    #define BLYNK_AUTH_TOKEN    "Isi_Token_Anda"
    ```
5.  Jika menggunakan jaringan WiFi selain Wokwi, perbarui nama WiFi dan kata sandinya:
    ```cpp
    char ssid[] = "Nama_WiFi_Anda";
    char pass[] = "Password_WiFi_Anda";
    ```
6.  Hubungkan ESP32 ke komputer dan unggah (Upload) kodenya.
7.  Buka Serial Monitor pada baud rate 115200 untuk memantau status koneksi.

## Lisensi

Proyek ini dilisensikan di bawah **MIT License** dengan ketentuan tambahan:
*   Bebas digunakan oleh siapa saja untuk eksperimen dan pengembangan.
*   **Dilarang keras** bagi rekan mahasiswa seangkatan untuk meniru atau menyalin kode ini selama periode pengumpulan tugas masih berlaku demi menghindari plagiarisme.

Lihat file `LICENSE` untuk detail teks lisensi selengkapnya.
