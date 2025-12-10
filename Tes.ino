#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>

// --- KONFIGURASI JARINGAN (WAJIB GANTI) ---
const char* ssid = "P";       // Ganti dengan SSID WiFi Anda
const char* password = "Qwertyuiop";  // Ganti dengan Password WiFi Anda
const char* hostname = "buzzer-1";             // Ganti dengan nomor buzzer yang unik (misal: buzzer-5)

// --- KONFIGURASI HARDWARE ---
const int buzzerPin = 2; // Ganti dengan nomor GPIO yang Anda gunakan (Contoh: GPIO 2)

// Inisialisasi WebServer pada port 80
WebServer server(80);

// ===================================
// FUNGSI UTAMA KONTROL WEB SERVER
// ===================================

// Fungsi yang dipanggil saat user mengakses root URL (http://buzzer-5.local/)
void handleRoot() {
  String html = "<html><body>";
  html += "<h2>Kontrol Buzzer " + String(hostname) + "</h2>";
  
  // KOREKSI ERROR: Mengubah string literal menjadi objek String() di awal.
  // Ini memungkinkan penggabungan string yang benar dengan operator '+'.
  html += String("<p>Status: ") + (digitalRead(buzzerPin) == HIGH ? "AKTIF" : "MATI") + "</p>";
  
  html += "<p><a href=\"/on\"> <button style=\"padding: 10px; background-color: green; color: white; font-size: 20px;\">NYALAKAN BUZZER</button></a></p>";
  html += "<p><a href=\"/off\"><button style=\"padding: 10px; background-color: red; color: white; font-size: 20px;\">MATIKAN BUZZER</button></a></p>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

// Fungsi yang dipanggil saat user mengakses http://buzzer-5.local/on
void handleBuzzerOn() {
  digitalWrite(buzzerPin, HIGH); // Nyalakan Buzzer (Active HIGH)
  Serial.println("Buzzer ON Command Received");
  server.sendHeader("Location", "/"); // Redirect kembali ke halaman utama
  server.send(302, "text/plain", "Buzzer On");
}

// Fungsi yang dipanggil saat user mengakses http://buzzer-5.local/off
void handleBuzzerOff() {
  digitalWrite(buzzerPin, LOW); // Matikan Buzzer
  Serial.println("Buzzer OFF Command Received");
  server.sendHeader("Location", "/"); // Redirect kembali ke halaman utama
  server.send(302, "text/plain", "Buzzer Off");
}

// Fungsi jika halaman tidak ditemukan
void handleNotFound() {
  String message = "File Not Found\n\n";
  message += "URI: ";
  message += server.uri();
  server.send(404, "text/plain", message);
}

// ===================================
// SETUP
// ===================================
void setup() {
  // Inisialisasi Serial (untuk debugging)
  Serial.begin(115200);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW); // Pastikan Buzzer mati saat start

  // Koneksi ke WiFi
  Serial.println("\nConnecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Inisialisasi mDNS (membuat alamat mudah diingat)
  if (MDNS.begin(hostname)) {
    Serial.println("mDNS responder started");
    Serial.print("Access at: http://");
    Serial.print(hostname);
    Serial.println(".local/");
  }

  // Definisikan rute (URLs) untuk Web Server
  server.on("/", handleRoot);
  server.on("/on", handleBuzzerOn);
  server.on("/off", handleBuzzerOff);
  server.onNotFound(handleNotFound);

  // Mulai Web Server
  server.begin();
  Serial.println("HTTP server started");
}

// ===================================
// LOOP
// ===================================
void loop() {
  server.handleClient();
}