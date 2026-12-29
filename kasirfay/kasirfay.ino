#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Preferences.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <time.h>
#include "dashboard.h"

// ===== IoT: ubah bagian ini =====
const char* WIFI_SSID = "NAMA_WIFI_ANDA";      // hotspot HP, harus 2,4 GHz
const char* WIFI_PASS = "PASSWORD_WIFI_ANDA";
const int WIFI_KANAL = 0;                    // 0 = cari sendiri
const String FIREBASE_URL = "https://kasir-kasiran-ed9cd-default-rtdb.firebaseio.com";  // tanpa / di akhir
const int SLOT = 30;                         // maksimal transaksi yang mengantre

// ===== Pin =====
// Next, Prev, Tambah, Kurang, Reset, Selesai
const uint8_t PIN_TOMBOL[6] = {13, 14, 25, 26, 27, 32};
const uint8_t PIN_BUZZER = 18;
const uint8_t PIN_SDA = 21;
const uint8_t PIN_SCL = 22;
enum { NEXT, PREV, TAMBAH, KURANG, RESET, SELESAI };
const unsigned long LAMA_TAHAN = 2000;               // ms

LiquidCrystal_I2C lcd(0x27, 16, 2);
Preferences simpanan;

// ===== Data =====
const char* NAMA[5] = {"NASI GORENG", "MIE AYAM", "SOTO AYAM", "ES TEH", "ES JERUK"};
const unsigned int HARGA[5] = {15, 12, 13, 5, 6};    // ribuan rupiah
unsigned int jml[5] = {0, 0, 0, 0, 0};
unsigned int total = 0;
uint8_t menu = 0;

unsigned int noTerakhir = 0;    // nomor transaksi terakhir
unsigned int idAktif = 0;       // 0 = belum ada transaksi pending
bool layarBayar = false;

bool lalu[6] = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH};
int tombolTahan = -1;
unsigned long mulaiTahan = 0;

byte mangkuk[8] = {0x0A,0x05,0x00,0x1F,0x1F,0x1F,0x0E,0x00};
byte gelas[8]   = {0x1F,0x11,0x1F,0x1F,0x1F,0x0E,0x0E,0x00};

byte centang[8] = {0x00,0x01,0x03,0x16,0x1C,0x08,0x00,0x00};
byte koin[8]    = {0x00,0x0E,0x13,0x15,0x13,0x0E,0x00,0x00};
byte hati[8]    = {0x00,0x0A,0x1F,0x1F,0x0E,0x04,0x00,0x00};

unsigned long waktuAnim = 0;
unsigned int frame = 0;

// ===== Buzzer: LEDC dipasang sekali, tanpa tone()/noTone() =====
void siapkanBuzzer() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_BUZZER, 2000, 10);
  ledcWriteTone(PIN_BUZZER, 0);
#else
  ledcSetup(0, 2000, 10);
  ledcAttachPin(PIN_BUZZER, 0);
  ledcWriteTone(0, 0);
#endif
}

void nyalaNada(unsigned int frekuensi) {             // 0 = diam
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWriteTone(PIN_BUZZER, frekuensi);
#else
  ledcWriteTone(0, frekuensi);
#endif
}

void matiNada() {
  nyalaNada(0);
}

void bip(unsigned int ms) {
  nyalaNada(2000);
  delay(ms);
  matiNada();
}

void hitungTotal() {
  total = 0;
  for (int k = 0; k < 5; k++) total += jml[k] * HARGA[k];
}

void tulisBaris(int y, const char* teks) {
  lcd.setCursor(0, y);
  lcd.print(teks);
}

// ===== Tampilan dan animasi =====
void tengah(int y, const char* teks) {                // teks rata tengah
  char baris[17];
  int n = strlen(teks);
  int kiri = (16 - n) / 2;
  snprintf(baris, sizeof(baris), "%*s%s%*s", kiri, "", teks, 16 - n - kiri, "");
  tulisBaris(y, baris);
}

void ikon(int x, int y, uint8_t nomor) {
  lcd.setCursor(x, y);
  lcd.write(byte(nomor));
}

void ketik(int y, const char* teks) {                 // efek mengetik
  int kiri = (16 - strlen(teks)) / 2;
  for (int i = 0; teks[i] != 0; i++) {
    lcd.setCursor(kiri + i, y);
    lcd.print(teks[i]);
    delay(60);
  }
}

void isiBar(int y, int jeda) {
  for (int x = 0; x < 16; x++) {
    ikon(x, y, 255);                                  // kotak penuh
    delay(jeda);
  }
}

// Lagu pembuka buatan sendiri, satu nada untuk satu kotak bar
void laguPembuka() {
  const int NADA[16] = {523, 659, 784, 659, 880, 784, 659, 523,
                        587, 698, 880, 698, 784, 988, 1047, 1047};
  for (int x = 0; x < 16; x++) {
    ikon(x, 1, 255);
    nyalaNada(NADA[x]);
    delay(x == 15 ? 400 : 130);
    matiNada();
    delay(20);
  }
}

void animasiSambutan() {
  lcd.clear();
  ikon(0, 0, 4);
  ikon(15, 0, 4);
  ketik(0, "SELAMAT DATANG");
  ketik(1, "KASIR MINI");
  delay(800);
  lcd.clear();
  tengah(0, "MENYIAPKAN...");
  laguPembuka();
  delay(200);
}

void gambarBayar() {
  const char* PESAN[3] = {"TOTAL BAYAR", "TAHAN SLS=LUNAS", "PREV = UBAH"};
  char harga[17];
  snprintf(harga, sizeof(harga), "Rp%u.000", total);
  tengah(0, harga);
  if (frame % 2 == 0) {                               // koin berkedip
    int kiri = (16 - strlen(harga)) / 2;
    ikon(kiri - 2, 0, 3);
    ikon(kiri + strlen(harga) + 1, 0, 3);
  }
  tengah(1, PESAN[(frame / 4) % 3]);
}

void animasiBayar() {
  if (!layarBayar || tombolTahan >= 0) return;
  if (millis() - waktuAnim < 400) return;
  waktuAnim = millis();
  frame++;
  gambarBayar();
}

void animasiLunas() {
  lcd.clear();
  isiBar(0, 20);
  isiBar(1, 20);
  lcd.clear();
  tengah(1, "TERIMA KASIH");
  const int NADA[3] = {1200, 1600, 2200};
  for (int i = 0; i < 3; i++) {
    tengah(0, "LUNAS");
    ikon(3, 0, 2);
    ikon(12, 0, 2);
    nyalaNada(NADA[i]);
    delay(150);
    matiNada();
    delay(100);
    tengah(0, "");
    delay(150);
  }
  tengah(0, "LUNAS");
  ikon(3, 0, 2);
  ikon(12, 0, 2);
  delay(1200);
}

void updateLCD() {
  char baris[17];
  lcd.clear();
  if (layarBayar) {
    frame = 0;
    waktuAnim = millis();
    gambarBayar();
    return;
  }
  lcd.setCursor(0, 0);
  lcd.write(byte(menu < 3 ? 0 : 1));                  // ikon makanan/minuman
  snprintf(baris, sizeof(baris), "%s %uK", NAMA[menu], HARGA[menu]);
  lcd.print(baris);
  if (total == 0) snprintf(baris, sizeof(baris), "x0 Rp0");
  else snprintf(baris, sizeof(baris), "x%u Rp%u.000", jml[menu], total);
  tulisBaris(1, baris);
}

// ===== Antrean dan pengiriman =====
Preferences antrean;
SemaphoreHandle_t kunci;
String uidAktif = "";                    // ID unik transaksi di Firebase

String kunciSlot(int s) { return "q" + String(s); }

// Simpan ke flash dulu. Status baru menimpa status lama transaksi yang sama.
void antre(const char* status) {
  if (uidAktif == "") uidAktif = String(esp_random(), HEX) + "-" + String(idAktif);
  time_t kini = time(nullptr);
  long long waktu = kini > 1700000000 ? (long long)kini * 1000 : 0;   // 0 = jam belum sinkron
  char angka[24];
  snprintf(angka, sizeof(angka), "%lld", waktu);

  String data = "{\"no\":" + String(idAktif) + ",\"status\":\"" + status +
                "\",\"total\":" + String(total * 1000UL) + ",\"waktu\":" + angka +
                ",\"waktuKirim\":{\".sv\":\"timestamp\"},\"item\":{";
  bool pertama = true;
  for (int k = 0; k < 5; k++) {
    if (jml[k] == 0) continue;
    if (!pertama) data += ",";
    data += "\"" + String(NAMA[k]) + "\":" + String(jml[k]);
    pertama = false;
  }
  data += "}}";

  String slot = kunciSlot(idAktif % SLOT);
  xSemaphoreTake(kunci, portMAX_DELAY);
  String lama = antrean.getString(slot.c_str(), "");
  if (lama != "" && !lama.startsWith(uidAktif + "\n"))
    Serial.println("PERINGATAN: antrean penuh, data terlama tertimpa");
  antrean.putString(slot.c_str(), uidAktif + "\n" + data);
  xSemaphoreGive(kunci);
}

void kirimAntrean() {
  if (WiFi.status() != WL_CONNECTED || FIREBASE_URL.indexOf("GANTI") >= 0) return;
  for (int s = 0; s < SLOT; s++) {
    String slot = kunciSlot(s);
    xSemaphoreTake(kunci, portMAX_DELAY);
    String isi = antrean.getString(slot.c_str(), "");
    xSemaphoreGive(kunci);
    if (isi == "") continue;

    int p = isi.indexOf('\n');
    WiFiClientSecure klien;
    klien.setInsecure();                 // cukup untuk prototipe
    HTTPClient http;
    http.begin(klien, FIREBASE_URL + "/transaksi/" + isi.substring(0, p) + ".json");
    int kode = http.PUT(isi.substring(p + 1));
    http.end();

    if (kode != 200) {
      Serial.printf("Gagal kirim (%d), dicoba lagi\n", kode);
      return;
    }
    xSemaphoreTake(kunci, portMAX_DELAY);
    if (antrean.getString(slot.c_str(), "") == isi) antrean.remove(slot.c_str());
    xSemaphoreGive(kunci);
    Serial.println("Terkirim ke Firebase");
  }
}

// Berjalan terpisah supaya tombol tidak macet saat internet lambat
void tugasKirim(void*) {
  for (;;) {
    kirimAntrean();
    vTaskDelay(pdMS_TO_TICKS(3000));
  }
}

// Ditampilkan di Serial Monitor dan dimasukkan ke antrean
void catat(const char* status) {
  Serial.printf("TRX #%u | %s |", idAktif, status);
  for (int k = 0; k < 5; k++)
    if (jml[k] > 0) Serial.printf(" %s x%u;", NAMA[k], jml[k]);
  Serial.printf(" total Rp%u.000\n", total);
  antre(status);
  dashboardCatat(idAktif, status, total, jml);
}

// Disimpan di flash supaya pesanan pending tidak hilang saat mati listrik
void simpanData() {
  simpanan.putUInt("no", noTerakhir);
  simpanan.putUInt("id", idAktif);
  simpanan.putString("uid", uidAktif);
  simpanan.putBool("bayar", layarBayar);
  simpanan.putBytes("jml", jml, sizeof(jml));
}

void muatData() {
  noTerakhir = simpanan.getUInt("no", 0);
  idAktif = simpanan.getUInt("id", 0);
  if (idAktif == 0) return;
  layarBayar = simpanan.getBool("bayar", false);
  simpanan.getBytes("jml", jml, sizeof(jml));
  uidAktif = simpanan.getString("uid", "");
  hitungTotal();
}

void kosongkan() {
  for (int k = 0; k < 5; k++) jml[k] = 0;
  total = 0;
  menu = 0;
  idAktif = 0;
  uidAktif = "";
  layarBayar = false;
}

void selesaikan(bool lunas) {
  catat(lunas ? "LUNAS" : "BATAL");
  kosongkan();
  simpanData();                                       // simpan dulu, baru animasi
  if (lunas) {
    animasiLunas();
  } else {
    lcd.clear();
    tengah(0, "DIBATALKAN");
    bip(300);
    delay(1000);
  }
  updateLCD();
}

void tekanSaatBayar(int t) {
  if (t == PREV) {                                    // kembali ubah pesanan
    layarBayar = false;
    simpanData();
    updateLCD();
    bip(30);
  } else if (t == SELESAI || t == RESET) {            // harus ditahan
    tombolTahan = t;
    mulaiTahan = millis();
    tengah(1, "");                                    // tempat bar proses
    bip(30);
  } else {
    bip(200);                                         // tombol dikunci
  }
}

void tekanSaatPesan(int t) {
  bool berhasil = true;

  if (t == NEXT) {
    menu = (menu + 1) % 5;
  } else if (t == PREV) {
    menu = (menu + 4) % 5;
  } else if (t == TAMBAH) {
    if (jml[menu] < 99) jml[menu]++; else berhasil = false;
  } else if (t == KURANG) {
    if (jml[menu] > 0) jml[menu]--; else berhasil = false;
  } else if (t == RESET) {
    if (idAktif != 0) catat("BATAL");
    kosongkan();
  } else if (t == SELESAI) {
    if (total == 0) {
      berhasil = false;
    } else {
      if (idAktif == 0) idAktif = ++noTerakhir;       // satu pesanan, satu ID
      layarBayar = true;
      catat("PENDING");
    }
  }

  hitungTotal();
  simpanData();
  updateLCD();
  bip(berhasil ? (t == RESET ? 200 : 30) : 200);
}

void cekTahan() {
  if (tombolTahan < 0) return;
  if (digitalRead(PIN_TOMBOL[tombolTahan]) == HIGH) { // dilepas terlalu cepat
    tombolTahan = -1;
    gambarBayar();
    return;
  }
  unsigned long lama = millis() - mulaiTahan;
  if (lama < LAMA_TAHAN) {                            // bar proses menahan
    int isi = lama * 16 / LAMA_TAHAN;
    for (int x = 0; x < isi; x++) ikon(x, 1, 255);
    return;
  }
  int t = tombolTahan;
  tombolTahan = -1;
  selesaikan(t == SELESAI);
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 6; i++) pinMode(PIN_TOMBOL[i], INPUT_PULLUP);
  siapkanBuzzer();

  Wire.begin(PIN_SDA, PIN_SCL);
  lcd.init();
  lcd.backlight();
  lcd.createChar(0, mangkuk);
  lcd.createChar(1, gelas);
  lcd.createChar(2, centang);
  lcd.createChar(3, koin);
  lcd.createChar(4, hati);

  simpanan.begin("kasir", false);
  muatData();

  kunci = xSemaphoreCreateMutex();
  antrean.begin("antrean", false);
  WiFi.mode(WIFI_STA);
  WiFi.persistent(false);
  WiFi.setAutoReconnect(true);
  if (WIFI_KANAL > 0) WiFi.begin(WIFI_SSID, WIFI_PASS, WIFI_KANAL);
  else WiFi.begin(WIFI_SSID, WIFI_PASS);                 // tidak menunggu, kasir tetap jalan
  configTime(7 * 3600, 0, "pool.ntp.org");             // WIB
  dashboardSiap();
  xTaskCreatePinnedToCore(tugasKirim, "kirim", 10240, NULL, 1, NULL, 0);
  animasiSambutan();
  updateLCD();
}

void loop() {
  for (int i = 0; i < 6; i++) {
    bool baca = digitalRead(PIN_TOMBOL[i]);
    if (baca != lalu[i]) {
      delay(20);                                      // debounce
      baca = digitalRead(PIN_TOMBOL[i]);
      if (baca != lalu[i]) {
        lalu[i] = baca;
        if (baca == LOW) {
          if (layarBayar) tekanSaatBayar(i);
          else tekanSaatPesan(i);
        }
      }
    }
  }
  cekTahan();
  animasiBayar();
  dashboardLoop();
}
