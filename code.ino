// ===== ISI DARI BLYNK (Firmware Configuration) =====
#define BLYNK_TEMPLATE_ID   "TMPL6wtYaAmHu"
#define BLYNK_TEMPLATE_NAME "SISTEM PENDETEKSI KEBAKARAN DAN PEMADAM OTOMATIS"
#define BLYNK_AUTH_TOKEN    "ISI TOKEN YANG SUDAH DIBERIKAN SESUAI PADA BLYNK"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// ===== WI-FI (harus 2,4 GHz) =====
char ssid[] = "Redmi Note 12";
char pass[] = "4444444";

// ===== Pemetaan pin =====
const int SENSOR_TENGAH = 32;  // LED kuning 
const int SENSOR_KIRI   = 33;  // LED merah
const int SENSOR_KANAN  = 34;  // LED hijau

const int LED_MERAH  = 25;
const int LED_KUNING = 26;
const int LED_HIJAU  = 27;

const int BUZZER = 23;
const int RELAY  = 19;   // jumper IN relay di D19

// Modul flame sensor: LOW = api terdeteksi
const int API = LOW;

// ===== Pengaturan waktu (milidetik) =====
const unsigned long TUNDA_NYALA     = 50;
const unsigned long MAKS_POMPA      = 20000;  // pompa maksimal 20 detik
const unsigned long ISTIRAHAT       = 3000;   // istirahat 3 detik
const unsigned long MAKS_MANUAL     = 10000;  // pompa manual otomatis berhenti 10 detik
const unsigned long INTERVAL_KEDIP  = 100;
const unsigned long INTERVAL_BUZZER = 250;
const unsigned long COOLDOWN_NOTIF  = 60000;  // jeda notifikasi per zona 60 detik
const unsigned long COBA_SAMBUNG    = 30000;  // coba sambung Blynk tiap 30 detik

// ===== Variabel =====
unsigned long waktuKedip = 0, waktuBuzzer = 0, waktuPesan = 0;
unsigned long mulaiApi = 0, mulaiPompa = 0, akhirPompa = 0;
unsigned long mulaiManual = 0, waktuCoba = 0;
unsigned long notifTerakhir[3] = {0, 0, 0};
bool zonaLalu[3] = {false, false, false};
bool statusKedip = false, statusBuzzer = false, pompaOn = false;
bool muteBuzzer = false, pompaManual = false;

// Nilai terakhir yang dikirim ke Blynk (kirim hanya jika berubah)
int  kirimV0 = -1, kirimV1 = -1, kirimV2 = -1, kirimV5 = -1;
String kirimV6 = "";

void relayNyala() { pinMode(RELAY, OUTPUT); digitalWrite(RELAY, LOW); }
void relayMati()  { pinMode(RELAY, INPUT); }

// ===== Dari Blynk ke alat =====
BLYNK_CONNECTED() {
  // Saat tersambung: reset tombol dan kirim ulang status
  muteBuzzer = false;
  pompaManual = false;
  Blynk.virtualWrite(V3, 0);
  Blynk.virtualWrite(V4, 0);
  kirimV0 = kirimV1 = kirimV2 = kirimV5 = -1;
  kirimV6 = "";
}

BLYNK_WRITE(V3) {            // tombol Mute Buzzer
  muteBuzzer = param.asInt();
}

BLYNK_WRITE(V4) {            // tombol Pompa Manual
  pompaManual = param.asInt();
  if (pompaManual) mulaiManual = millis();
}

void kirimInt(int pin, int nilai, int &terakhir) {
  if (nilai != terakhir && Blynk.connected()) {
    Blynk.virtualWrite(pin, nilai);
    terakhir = nilai;
  }
}

void notifJikaBaru(int zona, bool sekarang, const char* kodeEvent) {
  if (sekarang && !zonaLalu[zona] && Blynk.connected()) {
    if (notifTerakhir[zona] == 0 || millis() - notifTerakhir[zona] >= COOLDOWN_NOTIF) {
      Blynk.logEvent(kodeEvent);
      notifTerakhir[zona] = millis();
    }
  }
  zonaLalu[zona] = sekarang;
}

void setup() {
  relayMati();
  Serial.begin(115200);

  pinMode(SENSOR_TENGAH, INPUT);
  pinMode(SENSOR_KIRI, INPUT);
  pinMode(SENSOR_KANAN, INPUT);
  pinMode(LED_MERAH, OUTPUT);
  pinMode(LED_KUNING, OUTPUT);
  pinMode(LED_HIJAU, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  // Wi-Fi tidak memblokir program: alat tetap bekerja walau Wi-Fi mati
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, pass);
  Blynk.config(BLYNK_AUTH_TOKEN);
}

void loop() {
  // ----- Sambungan Blynk -----
  if (Blynk.connected()) {
    Blynk.run();
  } else if (WiFi.status() == WL_CONNECTED &&
             (waktuCoba == 0 || millis() - waktuCoba >= COBA_SAMBUNG)) {
    waktuCoba = millis();
    Blynk.connect(2000);
  }

  // ----- Baca sensor -----
  bool kiri   = digitalRead(SENSOR_KIRI)   == API;
  bool tengah = digitalRead(SENSOR_TENGAH) == API;
  bool kanan  = digitalRead(SENSOR_KANAN)  == API;
  bool adaApi = kiri || tengah || kanan;

  bool apiValid = false;
  if (adaApi) {
    if (mulaiApi == 0) mulaiApi = millis();
    if (millis() - mulaiApi >= TUNDA_NYALA) apiValid = true;
  } else {
    mulaiApi = 0;
  }

  // ----- Pompa manual berhenti otomatis -----
  if (pompaManual && millis() - mulaiManual >= MAKS_MANUAL) {
    pompaManual = false;
    if (Blynk.connected()) Blynk.virtualWrite(V4, 0);
  }

  // ----- LED berkedip -----
  if (millis() - waktuKedip >= INTERVAL_KEDIP) {
    waktuKedip = millis();
    statusKedip = !statusKedip;
  }
  digitalWrite(LED_MERAH,  kiri   ? statusKedip : LOW);
  digitalWrite(LED_KUNING, tengah ? statusKedip : LOW);
  digitalWrite(LED_HIJAU,  kanan  ? statusKedip : LOW);

  // ----- Buzzer (bisa di-mute dari Blynk) -----
  if (adaApi && !muteBuzzer) {
    if (millis() - waktuBuzzer >= INTERVAL_BUZZER) {
      waktuBuzzer = millis();
      statusBuzzer = !statusBuzzer;
    }
    digitalWrite(BUZZER, statusBuzzer);
  } else {
    statusBuzzer = false;
    digitalWrite(BUZZER, LOW);
  }

  // ----- Pompa: otomatis (api) atau manual (Blynk) -----
  bool mintaPompa = apiValid || pompaManual;
  if (!mintaPompa) {
    if (pompaOn) { relayMati(); pompaOn = false; akhirPompa = millis(); }
  } else if (!pompaOn) {
    if (akhirPompa == 0 || millis() - akhirPompa >= ISTIRAHAT) {
      relayNyala();
      pompaOn = true;
      mulaiPompa = millis();
    }
  } else if (millis() - mulaiPompa >= MAKS_POMPA) {
    relayMati();
    pompaOn = false;
    akhirPompa = millis();
  }

  // ----- Kirim status ke Blynk (hanya saat berubah) -----
  kirimInt(V0, kiri,    kirimV0);
  kirimInt(V1, tengah,  kirimV1);
  kirimInt(V2, kanan,   kirimV2);
  kirimInt(V5, pompaOn, kirimV5);

  String teks = "Aman";
  if (adaApi) {
    teks = "API di";
    if (kiri)   teks += " KIRI";
    if (tengah) teks += " TENGAH";
    if (kanan)  teks += " KANAN";
  }
  if (teks != kirimV6 && Blynk.connected()) {
    Blynk.virtualWrite(V6, teks);
    kirimV6 = teks;
  }

  // ----- Notifikasi ke HP -----
  notifJikaBaru(0, kiri,   "api_kiri");
  notifJikaBaru(1, tengah, "api_tengah");
  notifJikaBaru(2, kanan,  "api_kanan");

  // ----- Serial Monitor -----
  if (millis() - waktuPesan >= 500) {
    waktuPesan = millis();
    Serial.printf("Kiri:%d Tengah:%d Kanan:%d | Pompa:%s | Mute:%d | Blynk:%s\n",
                  digitalRead(SENSOR_KIRI), digitalRead(SENSOR_TENGAH),
                  digitalRead(SENSOR_KANAN), pompaOn ? "NYALA" : "mati",
                  muteBuzzer, Blynk.connected() ? "online" : "offline");
  }
}
