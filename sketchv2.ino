// Ini adalah kode dengan penambahan mode wifi, dan bisa di setting dari browser

#include <WiFi.h>
#include <WebServer.h>
#include <MD_Parola.h>
#include <MD_MAX72xx.h>

// --- KONEKSI WI-FI (Ganti dengan kredensial Anda) ---
const char* ssid = "Nama_WiFi_Anda"; 
const char* password = "Password_WiFi_Anda";

// --- KONFIGURASI HARDWARE MAX7219 ---
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW 
#define MAX_DEVICES 4 
#define CS_PIN 5 

// Pin lain (CLK dan DATA) akan otomatis menggunakan pin default SPI
// untuk ESP32 (CLK=GPIO18, DATA=GPIO23)

MD_Parola P = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);
WebServer server(80); // Inisialisasi Web Server pada port 80

// Variabel untuk teks yang akan ditampilkan
String currentText = "HELLO AMELIA | CONTROL VIA WIFI ";
char charArrayText[100]; // Buffer untuk MD_Parola

// --- FUNGSI UTAMA UNTUK MENAMPILKAN TEKS BARU ---
void displayText() {
  P.displayReset();
  
  // Konversi String ke char array yang dibutuhkan MD_Parola
  currentText.toCharArray(charArrayText, 100); 
  
  P.displayScroll(charArrayText, PA_LEFT, PA_SCROLL_LEFT, 0);
}

// --- FUNGSI UNTUK MENANGANI HALAMAN UTAMA (GET Request) ---
void handleRoot() {
  String html = "<html><head><title>IoT Text Controller</title>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1.0'></head>";
  html += "<body><h1>ESP32 Running Text Controller</h1>";
  html += "<p>Teks Saat Ini: <b>" + currentText + "</b></p>";
  
  // Form HTML untuk input teks baru
  html += "<form method='POST' action='/update'>";
  html += "Masukkan Teks Baru:<br>";
  html += "<input type='text' name='newText' maxlength='90' style='width: 300px;' required><br><br>";
  html += "<input type='submit' value='Update Text'>";
  html += "</form></body></html>";
  
  server.send(200, "text/html", html);
}

// --- FUNGSI UNTUK MENANGANI PENGIRIMAN FORM (POST Request) ---
void handleUpdate() {
  if (server.hasArg("newText")) {
    String newText = server.arg("newText");
    
    // Logika: Memastikan teks tidak kosong
    if (newText.length() > 0) {
      currentText = newText;
      Serial.println("Teks Diperbarui: " + currentText);
      displayText(); // Panggil fungsi untuk menampilkan teks baru
    }
  }
  // Redirect kembali ke halaman utama
  server.sendHeader("Location", "/");
  server.send(302, "text/plain", "");
}

// --- VOID SETUP ---
void setup() {
  Serial.begin(115200);
  
  // 1. Inisialisasi Matriks
  P.begin();
  P.setIntensity(0); 
  P.setTextEffect(PA_SCROLL_LEFT, PA_SCROLL_LEFT);
  P.setSpeed(50); 
  
  // 2. Inisialisasi Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Menghubungkan ke WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nTerhubung! IP Address: ");
  Serial.println(WiFi.localIP());

  // 3. Konfigurasi Web Server
  server.on("/", HTTP_GET, handleRoot); // Handle GET request ke root
  server.on("/update", HTTP_POST, handleUpdate); // Handle POST request dari form
  server.begin(); // Server mulai mendengarkan
  Serial.println("Web Server berjalan.");
  
  // 4. Tampilkan Teks Awal
  displayText();
}

// --- VOID LOOP ---
void loop() {
  // Tugas 1: Mengelola Animasi Teks
  if (P.displayAnimate()) {
    // Ulangi teks jika sudah selesai berjalan
    P.displayReset();
    P.displayScroll(charArrayText, PA_LEFT, PA_SCROLL_LEFT, 0);
  }
  
  // Tugas 2: Mengelola Permintaan Server
  server.handleClient();
}
