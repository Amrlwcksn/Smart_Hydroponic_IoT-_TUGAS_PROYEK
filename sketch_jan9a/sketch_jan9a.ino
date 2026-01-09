/***************************************************
  FAKULTAS PENDIDIKAN MATEMATIKA, ILMU PENGETAHUAN ALAM
  DAN TEKNOLOGI INFORMASI
  TUGAS PROYEK SEMESTER GASAL TAHUN 2025/2026

  Program Studi   : Pendidikan Teknologi Informasi
  Mata Kuliah     : Internet of Things (IoT)
  Semester        : 3 Kelas A dan B
  Dosen Pengampu  : Bambang Hadi Kunaryo, S.T., M.T.
  Hari, tanggal   : Kamis, 8 – 11 Januari 2026

  Nama            : Ahmad Amirul Wicaksono
  NPM             : 24340013

  Smart Hydroponic IoT - ESP32 + Blynk
  Monitoring:
  - Suhu & Kelembapan (DHT22)
  - Level Air (Ultrasonic)
  - Intensitas Cahaya (LDR)
  - pH Air (Simulasi Potensiometer)
  Kontrol:
  - Pompa Air (Relay via Blynk)
***************************************************/

/***************************************************
Wiring Diagram 
  -DHT 22 
    gnd -> gnd
    vcc -> 3v3
    Data -> Gpio 15
  
  -Ultrasonic HC-SR04
    gnd -> gnd
    vcc -> 3v3
    TRIG -> gpio 5
    ECHO -> gpio 18
  
  -Potensiometer (Simulasi pH Air)
    gnd -> gnd
    vcc -> 3v3
    SIG -> gpio 35
  
  -LDR Module
    gnd -> gnd
    vcc -> 3v3
    Ao -> gpio 34

  -Relay
    gnd -> gnd
    vcc -> 3v3
    IN -> gpio 23
***************************************************/



// ===== BLYNK CONFIG =====
#define BLYNK_TEMPLATE_ID   "Template_ID_Anda"
#define BLYNK_TEMPLATE_NAME "Nama_Template_Anda"
#define BLYNK_AUTH_TOKEN    "Token_Anda"

// ===== LIBRARY =====
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// ===== WIFI (WOKWI) =====
char ssid[] = "Wokwi-GUEST";
char pass[] = "";

// ===== PIN DEFINISI =====
#define RELAY_PIN   23

#define DHT_PIN     15
#define DHT_TYPE    DHT22

#define TRIG_PIN    5
#define ECHO_PIN    18

#define LDR_PIN     34
#define POT_PIN     35

// ===== OBJEK =====
DHT dht(DHT_PIN, DHT_TYPE);
BlynkTimer timer;

// ===== VARIABEL =====
bool pompaStatus = false;

// ===== KONTROL POMPA DARI BLYNK =====
BLYNK_WRITE(V5) {          // Pin Button Pompa pada Datastreams
  pompaStatus = param.asInt();
  digitalWrite(RELAY_PIN, pompaStatus);

  Serial.print("Pompa: ");
  Serial.println(pompaStatus ? "ON" : "OFF");
}

// ===== FUNGSI BACA & KIRIM SENSOR =====
void kirimDataSensor() {

  // --- DHT22 ---
  float suhu = dht.readTemperature();
  float kelembapan = dht.readHumidity();

  if (!isnan(suhu) && !isnan(kelembapan)) {
    Blynk.virtualWrite(V0, suhu); // Pin inisialisasi suhu pada Datastreams
    Blynk.virtualWrite(V1, kelembapan); //Pin inisialisasi kelembapan pada Datastreams
  }

  // --- ULTRASONIC ---
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long durasi = pulseIn(ECHO_PIN, HIGH, 30000);
  float jarak = durasi * 0.034 / 2;
  Blynk.virtualWrite(V2, jarak); // Pin inisialisasi jarak air pada Datastreams

  // --- LDR ---
  int cahaya = analogRead(LDR_PIN);
  Blynk.virtualWrite(V3, cahaya); // Pin inisialisasi intensitas cahaya pada Datastreams

  // --- pH (SIMULASI) ---
  int potValue = analogRead(POT_PIN);
  float ph = (potValue / 4095.0) * 14.0;
  Blynk.virtualWrite(V4, ph); //Pin inisialisasi kualitas pH pada Datastreams

  Serial.println("Data sensor terkirim ke Blynk");
}

// ===== SETUP =====
void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(RELAY_PIN, LOW);

  dht.begin();

  Serial.println("Menghubungkan ke Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Update sensor tiap 2 detik
  timer.setInterval(2000L, kirimDataSensor);
}

// ===== LOOP =====
void loop() {
  Blynk.run();
  timer.run();
}
