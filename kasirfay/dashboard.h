#pragma once
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <SPI.h>
#include <SD.h>
#include <time.h>
#include "dashboard_html.h"

// Riwayat 50 transaksi terakhir, disimpan di SD card bila terpasang (jika tidak, di RAM)
// SCK bukan GPIO 18 karena 18 dipakai buzzer
const int SD_SCK = 17, SD_MISO = 19, SD_MOSI = 23, SD_CS = 5;
bool sdAda = false;
struct Riwayat { uint32_t no, waktu, total; uint8_t status; uint8_t qty[5]; };
const int MAKS_RIWAYAT = 50;
const char* MENU_WEB[5] = {"Nasi Goreng", "Mie Ayam", "Soto Ayam", "Es Teh", "Es Jeruk"};  // urutan sama dengan NAMA
const unsigned long HARGA_WEB[5] = {15000, 12000, 13000, 5000, 6000};

Riwayat riwayat[MAKS_RIWAYAT];
int jumlahRiwayat = 0;
WebServer server(80);
bool mdnsAktif = false;

// total dalam ribuan rupiah, seperti di program kasir
void dashboardCatat(uint32_t no, const char* status, unsigned int total, const unsigned int qty[5]) {
  int i = 0;
  while (i < jumlahRiwayat && riwayat[i].no != no) i++;
  if (i == jumlahRiwayat) {                    // transaksi baru
    if (jumlahRiwayat == MAKS_RIWAYAT) {       // penuh: buang yang terlama
      memmove(riwayat, riwayat + 1, sizeof(Riwayat) * (MAKS_RIWAYAT - 1));
      i--;
    } else {
      jumlahRiwayat++;
    }
    riwayat[i].no = no;
  }
  time_t kini = time(nullptr);
  riwayat[i].waktu = kini > 1700000000 ? kini : 0;   // 0 = jam belum sinkron
  riwayat[i].total = total * 1000UL;
  riwayat[i].status = status[0] == 'L' ? 1 : status[0] == 'B' ? 2 : 0;
  for (int k = 0; k < 5; k++) riwayat[i].qty[k] = qty[k];

  if (!sdAda) return;                              // tanpa kartu: hanya di RAM
  File f = SD.open("/riwayat.bin", FILE_WRITE);
  if (f) { f.write((const uint8_t*)riwayat, sizeof(Riwayat) * jumlahRiwayat); f.close(); }

  char kapan[20] = "-";                            // catatan untuk dibuka di Excel
  struct tm tmLokal;
  if (riwayat[i].waktu && localtime_r(&kini, &tmLokal)) strftime(kapan, sizeof(kapan), "%Y-%m-%d %H:%M:%S", &tmLokal);
  f = SD.open("/transaksi.csv", FILE_APPEND);
  if (f) { f.printf("%lu,%s,%s,%lu\n", (unsigned long)no, kapan, status, (unsigned long)riwayat[i].total); f.close(); }
  else Serial.println("Gagal menulis ke SD card");
}

void kirimCors() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

void cetakStatusDashboard() {
  bool terhubung = WiFi.status() == WL_CONNECTED;
  Serial.println("=== Status Dashboard Kasir Mini ===");
  if (terhubung) {
    Serial.println("WiFi      : TERHUBUNG (" + WiFi.SSID() + ", RSSI " + String(WiFi.RSSI()) + " dBm)");
    Serial.println("Dashboard : http://" + WiFi.localIP().toString());
    if (mdnsAktif) Serial.println("mDNS      : http://kasir.local");
  } else {
    Serial.println("WiFi      : TERPUTUS (menyambungkan ulang...)");
  }
  Serial.println(String("SD card   : ") + (sdAda ? "Aktif" : "Belum terpasang (riwayat di RAM)"));
  Serial.println("Riwayat   : " + String(jumlahRiwayat) + " / " + String(MAKS_RIWAYAT));
  Serial.println("===================================");
}

void kirimData() {
  bool terhubung = WiFi.status() == WL_CONNECTED;
  bool jamSinkron = time(nullptr) > 1700000000;
  String j;
  j.reserve(256 + jumlahRiwayat * 96);
  j += "{\"sd\":";
  j += sdAda ? "true" : "false";
  j += ",\"ip\":\"";
  j += terhubung ? WiFi.localIP().toString() : "";
  j += "\",\"rssi\":";
  j += terhubung ? String(WiFi.RSSI()) : "null";
  j += ",\"jamSinkron\":";
  j += jamSinkron ? "true" : "false";
  j += ",\"menu\":[";
  for (int k = 0; k < 5; k++) {
    if (k) j += ",";
    j += "\"";
    j += MENU_WEB[k];
    j += "\"";
  }
  j += "],\"harga\":[";
  for (int k = 0; k < 5; k++) {
    if (k) j += ",";
    j += String(HARGA_WEB[k]);
  }
  j += "],\"trx\":[";
  for (int i = 0; i < jumlahRiwayat; i++) {
    Riwayat &r = riwayat[i];
    if (i) j += ",";
    j += "{\"no\":" + String(r.no) + ",\"waktu\":" + String(r.waktu) +
         ",\"total\":" + String(r.total) + ",\"status\":" + String(r.status) + ",\"qty\":[";
    for (int k = 0; k < 5; k++) {
      if (k) j += ",";
      j += String(r.qty[k]);
    }
    j += "]}";
  }
  j += "]}";
  kirimCors();
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", j);
}

void kirimHalaman() {
  if (sdAda && SD.exists("/index.html")) {
    File f = SD.open("/index.html", FILE_READ);
    if (f) {
      server.streamFile(f, "text/html; charset=utf-8");
      f.close();
      return;
    }
  }
  server.send_P(200, "text/html; charset=utf-8", DASHBOARD_HTML);
}

// Panggil setelah WiFi.begin()
void dashboardSiap() {
  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  sdAda = SD.begin(SD_CS, SPI);
  if (!sdAda) {
    Serial.println("SD card belum terpasang: riwayat di RAM, dashboard dari memori ESP32");
  } else {
    File f = SD.open("/riwayat.bin");
    if (f) {
      size_t n = f.size();
      if (n <= sizeof(riwayat) && n % sizeof(Riwayat) == 0)
        jumlahRiwayat = f.read((uint8_t*)riwayat, n) / sizeof(Riwayat);
      f.close();
    }
    if (!SD.exists("/index.html")) {
      Serial.println("index.html tidak ada di SD card: memakai dashboard dari memori ESP32");
    }
  }
  server.on("/", HTTP_GET, kirimHalaman);
  server.on("/index.html", HTTP_GET, kirimHalaman);
  server.on("/data", HTTP_GET, kirimData);
  server.on("/data", HTTP_OPTIONS, []() {
    kirimCors();
    server.send(204);
  });
  server.onNotFound([]() {
    kirimCors();
    server.send(404, "text/plain", "Halaman tidak ditemukan");
  });
  server.begin();
}

// Panggil di loop()
void dashboardLoop() {
  server.handleClient();
  static bool tersambung = false;
  bool kini = WiFi.status() == WL_CONNECTED;
  if (kini && !tersambung) {
    if (!mdnsAktif) mdnsAktif = MDNS.begin("kasir");
    Serial.println("Dashboard: http://" + WiFi.localIP().toString());
    if (mdnsAktif) Serial.println("Dashboard mDNS: http://kasir.local");
  } else if (!kini && tersambung) {
    if (mdnsAktif) {
      MDNS.end();
      mdnsAktif = false;
    }
    Serial.println("WiFi terputus, menyambungkan ulang...");
  }
  tersambung = kini;

  if (Serial.available()) {
    while (Serial.available()) Serial.read();
    cetakStatusDashboard();
  }
}
