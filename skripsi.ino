#include <Arduino.h>
#include <WiFi.h>
#include <ThingSpeak.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include "SVMClassifier.h"  // Model TinyML export
// ===== OLED Setup =====
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
// ===== Pin RS485 (ESP32-C3 SuperMini) =====
#define DE 3
#define RE 2
#define TXD 9
#define RXD 10
// ===== I2C OLED: SDA=6, SCL=7 =====
#define SDA_PIN 6
#define SCL_PIN 7
// ===== WiFi & ThingSpeak =====
const char* ssid = "vins";
const char* password = "12345678";
WiFiClient client;
unsigned long myChannelNumber = 2980779;
const char* myWriteAPIKey = "RAUJN1MNE24GDLAT";
// RS485 request frame
uint8_t Com[8] = { 0x01, 0x03, 0x00, 0x00, 0x00, 0x04, 0x44, 0x09 };
// Sensor data
float tem, hum, ph;
int ec;
// Classifier
Eloquent::ML::Port::SVM classifier;
// Waktu dan halaman untuk ganti OLED
unsigned long lastSwitch = 0;
int page = 0;
// ===== Fungsi Tampilkan OLED & Serial =====
void printLineOLEDSerial(String line) {
  Serial.println(line);
  display.println(line);
}
void setup() {
  Serial.begin(115200);
  Serial1.begin(9600, SERIAL_8N1, RXD, TXD);
  pinMode(DE, OUTPUT);
  pinMode(RE, OUTPUT);
  // I2C OLED Init
  Wire.begin(SDA_PIN, SCL_PIN);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(" Gagal inisialisasi OLED");
    while (1)
      ;
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  printLineOLEDSerial("Inisialisasi...");
  display.display();
  // WiFi Setup
  WiFi.begin(ssid, password);
  Serial.print("Menghubungkan ke WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n WiFi Terhubung!");
  ThingSpeak.begin(client);
}
void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(ssid, password);
    delay(5000);
    return;
  }
  readHumitureECPH();
  // Prediksi dan klasifikasi
  float inputFeatures[] = { ph, hum, tem, (float)ec };
  int klasifikasiValue = classifier.predict(inputFeatures);
  String klasifikasi;
  switch (klasifikasiValue) {
    case 1: klasifikasi = "SUBUR"; break;
    case 0: klasifikasi = "TIDAK SUBUR"; break;
    default: klasifikasi = "TIDAK DIKETAHUI"; break;
  }
  // Tampilan OLED berganti setiap 3 detik
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);  // Ukuran font besar
  switch (page) {
    case 0:
      display.println("Suhu: " + String(tem, 1) + "C");
      display.println(klasifikasiSuhu(tem));  // tampil di baris bawah
      Serial.println("Suhu: " + String(tem, 1) + "C | " + klasifikasiSuhu(tem));
      display.println("Hum : " + String(hum, 1) + "%");
      display.println(klasifikasiKelembapan(hum));
      Serial.println("Hum : " + String(hum, 1) + "% | " + klasifikasiKelembapan(hum));
      break;
    case 1:
      display.println("pH : " + String(ph, 1));
      display.println(klasifikasiPH(ph));
      Serial.println("pH : " + String(ph, 1) + " | " + klasifikasiPH(ph));
      display.println("EC : " + String(ec));
      display.println(klasifikasiEC(ec));
      Serial.println("EC : " + String(ec) + " | " + klasifikasiEC(ec));
      display.println("Klasifikasi Tanah:");
      display.println(klasifikasi);
      Serial.println("Klasifikasi Tanah: " + klasifikasi);
      break;
  }
  display.display();
  if (millis() - lastSwitch > 750) {
    page = (page + 1) % 2;
    lastSwitch = millis();
  }
  // Kirim ke ThingSpeak
  ThingSpeak.setField(1, tem);
  ThingSpeak.setField(2, hum);
  ThingSpeak.setField(3, ec);
  ThingSpeak.setField(4, ph);
  ThingSpeak.setField(5, klasifikasiValue);
  ThingSpeak.setStatus(klasifikasi);
  int status = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  if (status == 200) Serial.println(" Data berhasil dikirim ke ThingSpeak.");
  else {
    Serial.print(" Gagal kirim data: ");
    Serial.println(status);
  }
  delay(15000);  // Jeda kirim ke ThingSpeak
}
// ===== Baca Data dari Sensor RS485 =====
void readHumitureECPH(void) {
  uint8_t Data[13] = { 0 };
  uint8_t ch = 0;
  bool flag = true;
  while (flag) {
    digitalWrite(DE, HIGH);
    digitalWrite(RE, HIGH);
    delay(100);
    Serial1.write(Com, 8);
    delay(10);
    if (readN(&ch, 1) == 1 && ch == 0x01) {
      Data[0] = ch;
      if (readN(&ch, 1) == 1 && ch == 0x03) {
        Data[1] = ch;
        if (readN(&ch, 1) == 1 && ch == 0x08) {
          Data[2] = ch;
          if (readN(&Data[3], 10) == 10) {
            if (CRC16_2(Data, 11) == (Data[11] * 256 + Data[12])) {
              hum = (Data[3] * 256 + Data[4]) / 10.0;
              tem = (Data[5] * 256 + Data[6]) / 10.0;
              ec = Data[7] * 256 + Data[8];
              ph = (Data[9] * 256 + Data[10]) / 10.0;
              flag = false;
            }
          }
        }
      }
    }
    Serial1.flush();
  }
}
uint8_t readN(uint8_t* buf, size_t len) {
  digitalWrite(DE, LOW);
  digitalWrite(RE, LOW);
  size_t offset = 0, left = len;
  int timeout = 500;
  long curr = millis();
  while (left) {
    if (Serial1.available()) {
      buf[offset++] = Serial1.read();
      left--;
    }
    if (millis() - curr > timeout) break;
  }
  return offset;
}
unsigned int CRC16_2(unsigned char* buf, int len) {
  unsigned int crc = 0xFFFF;
  for (int pos = 0; pos < len; pos++) {
    crc ^= (unsigned int)buf[pos];
    for (int i = 0; i < 8; i++) {
      if (crc & 0x0001) {
        crc >>= 1;
        crc ^= 0xA001;
      } else {
        crc >>= 1;
      }
    }
  }
  crc = ((crc & 0x00ff) << 8) | ((crc & 0xff00) >> 8);
  return crc;
}
// ===== Klasifikasi Manual =====
String klasifikasiPH(float ph) {
  if (ph < 4.5) return "Sangat Asam";
  else if (ph <= 5.5) return "Asam";
  else if (ph <= 6.5) return "Agak Asam";
  else if (ph <= 7.5) return "Netral";
  else if (ph <= 8.5) return "Agak Basa";
  else return "Basa";
}
String klasifikasiEC(int ec) {
  float dSm = ec / 1000.0;
  if (dSm < 2) return "Tidak Salin";
  else if (dSm <= 4) return "Sedikit Salin";
  else if (dSm <= 8) return "Moderat Salin";
  else if (dSm <= 16) return "Sangat Salin";
  else return "Ekstrem Salin";
}
String klasifikasiKelembapan(float hum) {
  if (hum < 10) return "Sangat Kering";
  else if (hum <= 20) return "Kering";
  else if (hum <= 40) return "Cukup Lembap";
  else if (hum <= 60) return "Lembap";
  else return "Jenuh Air";
}
String klasifikasiSuhu(float suhu) {
  if (suhu < 5) return "Sangat Dingin";
  else if (suhu <= 15) return "Dingin";
  else if (suhu <= 25) return "Optimal";
  else if (suhu <= 35) return "Hangat";
  else return "Panas";
}