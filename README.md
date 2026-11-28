# SISTEM PENDETEKSI API DAN PEMADAM OTOMATIS BERBASIS ESP32🔥

<p align="left">
  <b>Internet of Things (IoT) Project</b>
  <br>
  Sistem Peringatan Dini Kebakaran dengan ESP32 dan Blynk IoT
</p>

---

## 📌 1. Tentang Proyek

**Sistem Pendeteksi Kebakaran dan Pemadam Otomatis Berbasis ESP32** merupakan proyek Internet of Things (IoT) yang dirancang untuk mendeteksi keberadaan api, memberikan peringatan dini, dan melakukan pemadaman secara otomatis menggunakan pompa air mini.

Sistem ini menggunakan tiga buah *flame sensor* yang ditempatkan pada zona kiri, tengah, dan kanan. ESP32 berfungsi sebagai mikrokontroler utama yang memproses data sensor serta mengendalikan LED, buzzer, dan relay.

Dengan memanfaatkan koneksi Wi-Fi dan platform **Blynk IoT**, pengguna juga dapat memantau kondisi sistem, menerima notifikasi kebakaran, mematikan buzzer, serta mengontrol pompa secara manual melalui smartphone.

### 🎯 2. Tujuan Pembuatan

Proyek ini dibuat dengan beberapa tujuan:

1. Merancang dan membangun sistem pendeteksi kebakaran serta pemadam api otomatis berbasis ESP32.
2. Mengintegrasikan flame sensor untuk mendeteksi keberadaan api pada tiga zona berbeda.
3. Menghubungkan perangkat dengan Blynk IoT agar kondisi sistem dapat dipantau dari jarak jauh.
4. Memberikan peringatan melalui LED, buzzer, dan notifikasi pada smartphone.
5. Mengembangkan pemanfaatan teknologi Internet of Things dalam bidang keamanan dan keselamatan.

### 💡 3. Manfaat Sistem

- **Peringatan dini:** Membantu mendeteksi indikasi kebakaran sejak dini.
- **Pemantauan jarak jauh:** Memungkinkan pengguna memantau kondisi sensor melalui aplikasi Blynk.
- **Pemadaman otomatis:** Pompa air mini dapat bekerja secara otomatis ketika api terdeteksi.
- **Informasi lokasi api:** Membantu mengetahui zona api, yaitu kiri, tengah, atau kanan.
- **Kontrol manual:** Pengguna dapat mengaktifkan pompa dan mematikan buzzer melalui smartphone.
- **Media pembelajaran:** Menambah pengalaman dalam bidang elektronika, pemrograman mikrokontroler, dan Internet of Things.

---

## 🧰 4. Alat dan Bahan

### A. Alat

| No. | Nama Alat | Jumlah | Fungsi |
|---|---|---:|---|
| 1 | Laptop + Arduino IDE | 1 | Menulis dan mengunggah program |
| 2 | Smartphone + Blynk IoT | 1 | Memantau dan mengontrol sistem |
| 3 | Wi-Fi / Hotspot | 1 | Menghubungkan ESP32 ke internet |
| 4 | Korek api | 1 | Pengujian sensor dalam kondisi terkendali |

### B. Bahan dan Komponen

| No. | Nama Komponen | Jumlah |
|---|---|---:|
| 1 | ESP32 DevKit V1 | 1 |
| 2 | Flame Sensor 3,3V | 3 |
| 3 | LED Merah | 1 |
| 4 | LED Kuning | 1 |
| 5 | LED Hijau | 1 |
| 6 | Resistor 220 Ω | 3 |
| 7 | Active Buzzer 3,3V | 1 |
| 8 | Breadboard Mini 400 Pin | 1 |
| 9 | Kabel USB | 1 |
| 10 | Kabel Jumper Male to Male | Secukupnya |
| 11 | Kabel Jumper Male to Female | Secukupnya |
| 12 | Kabel Jumper Female to Female | Secukupnya |
| 13 | Transistor 2N2222 | 1 |
| 14 | Resistor 1 kΩ | 1 |
| 15 | Relay 5V 1 Channel | 1 |
| 16 | Pompa Air Mini | 1 |
| 17 | Dioda 1N4007 | 1 |
| 18 | Selang Silikon | 1 |
| 19 | Kabel Serabut | Secukupnya |
| 20 | Kabel Ties | Secukupnya |
| 21 | Holder Battery | 1 |
| 22 | Battery AA | 3 |
| 23 | Casing / Diorama | 1 |

---

## 🔌 5. Konfigurasi Pin ESP32

Berikut merupakan konfigurasi koneksi antara ESP32 dengan komponen berdasarkan rangkaian proyek.

### A. Konfigurasi Flame Sensor

| No. | Komponen | Pin Komponen | Pin ESP32 |
|---|---|---|---|
| 1 | Sensor Api Tengah | DO | GPIO 32 |
| 2 | Sensor Api Kiri | DO | GPIO 33 |
| 3 | Sensor Api Kanan | DO | GPIO 34 |
| 4 | Semua Flame Sensor | VCC | 3V3 |
| 5 | Semua Flame Sensor | GND | GND |

### B. Konfigurasi LED

| No. | Komponen | Pin ESP32 | Keterangan |
|---|---|---|---|
| 1 | LED Merah | GPIO 25 | Indikator zona kiri |
| 2 | LED Kuning | GPIO 26 | Indikator zona tengah |
| 3 | LED Hijau | GPIO 27 | Indikator zona kanan |

Setiap LED menggunakan resistor 220 Ω sebagai pembatas arus.

### C. Konfigurasi Buzzer

| No. | Komponen | Pin / Koneksi |
|---|---|---|
| 1 | Buzzer (+) | Rel positif breadboard |
| 2 | Buzzer (-) | Kolektor transistor melalui rangkaian |
| 3 | Transistor Emitter | GND |
| 4 | Transistor Base | GPIO 23 melalui resistor 1 kΩ |
| 5 | Transistor Collector | Buzzer (-) |

Transistor 2N2222 digunakan sebagai saklar elektronik untuk mengendalikan buzzer.

### D. Konfigurasi Relay dan Pompa

| No. | Komponen | Pin / Koneksi |
|---|---|---|
| 1 | Relay VCC | VIN ESP32 |
| 2 | Relay GND | GND ESP32 |
| 3 | Relay IN | GPIO 19 |
| 4 | Relay COM | Kabel positif holder baterai |
| 5 | Relay NO | Kabel positif pompa |
| 6 | Relay NC | Tidak digunakan |
| 7 | Kabel negatif pompa | Kabel negatif holder baterai |

Dioda 1N4007 dipasang pada rangkaian pompa untuk membantu melindungi rangkaian dari arus balik.

**Catatan:** Pompa menggunakan sumber daya terpisah dari tiga baterai AA melalui rangkaian relay.

### E. Ringkasan Pin ESP32

| GPIO ESP32 | Fungsi |
|---|---|
| 23 | Kontrol Buzzer |
| 25 | LED Merah |
| 26 | LED Kuning |
| 27 | LED Hijau |
| 32 | Flame Sensor Tengah |
| 33 | Flame Sensor Kiri |
| 34 | Flame Sensor Kanan |
| 19 | Kontrol Relay |

---

## 💻 6. Cara Upload Program ke ESP32

Program dibuat menggunakan **Arduino IDE** dengan bantuan library Blynk.

### A. Persiapan Software

1. Install Arduino IDE pada laptop.
2. Tambahkan board ESP32 melalui Board Manager.
3. Install library **Blynk** dari Volodymyr Shymanskyy melalui Library Manager.
4. Siapkan akun dan konfigurasi perangkat pada Blynk IoT.

### B. Konfigurasi Blynk IoT

Buat template dengan konfigurasi berikut:

| Pengaturan | Isi |
|---|---|
| Template Name | SISTEM PENDETEKSI KEBAKARAN DAN PEMADAM OTOMATIS |
| Hardware | ESP32 |
| Connection Type | WiFi |
| Device Name | ESP32 Fire Detector |

Buat datastream berikut:

| Virtual Pin | Nama Datastream | Fungsi |
|---|---|---|
| V0 | Sensor Kiri | Status sensor kiri |
| V1 | Sensor Tengah | Status sensor tengah |
| V2 | Sensor Kanan | Status sensor kanan |
| V3 | Mute Buzzer | Kontrol buzzer |
| V4 | Pompa Manual | Kontrol pompa manual |
| V5 | Status Pompa | Status pompa |
| V6 | Status Teks | Informasi kondisi sistem |

Buat tiga event notifikasi:

- `api_kiri`
- `api_tengah`
- `api_kanan`

Setelah selesai, buat perangkat melalui menu **Devices → New Device → From Template**.

### C. Konfigurasi Program

Buka kode program di Arduino IDE, kemudian sesuaikan konfigurasi berikut:

**1. Masukkan konfigurasi Blynk**

```cpp
#define BLYNK_TEMPLATE_ID "ISI_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "SISTEM PENDETEKSI KEBAKARAN DAN PEMADAM OTOMATIS"
#define BLYNK_AUTH_TOKEN "ISI_AUTH_TOKEN"
```

**2. Masukkan konfigurasi Wi-Fi**

```cpp
char ssid[] = "NAMA_WIFI";
char pass[] = "PASSWORD_WIFI";
```

Gunakan jaringan Wi-Fi 2,4 GHz.

**Penting:** Jangan mengunggah BLYNK_AUTH_TOKEN atau password Wi-Fi asli ke repository publik GitHub.

### D. Upload Program

1. Hubungkan ESP32 ke laptop menggunakan kabel USB yang mendukung transfer data.
2. Buka program melalui Arduino IDE.
3. Pilih **Tools → Board → ESP32 Arduino → ESP32 Dev Module**.
4. Pilih port ESP32 melalui **Tools → Port**.
5. Klik tombol **Verify (✓)** untuk memeriksa program.
6. Pastikan proses kompilasi berhasil dengan tulisan `Done compiling`.
7. Klik tombol **Upload (→)** untuk mengunggah program.
8. Tunggu hingga proses upload selesai.
9. Buka **Serial Monitor**.
10. Atur baud rate menjadi `115200`.
11. Pastikan koneksi Blynk berhasil dan perangkat menunjukkan status **Online**.

---

## ⚙️ 7. Cara Kerja Sistem

Sistem bekerja secara otomatis dengan memanfaatkan tiga flame sensor yang bertugas mendeteksi keberadaan api pada zona kiri, tengah, dan kanan.

Berikut tahapan cara kerja sistem:

### 1. Inisialisasi Sistem

ESP32 diaktifkan dan mulai menginisialisasi seluruh komponen, termasuk sensor api, LED, buzzer, relay, serta koneksi Wi-Fi dan Blynk IoT.

### 2. Pendeteksian Api

Ketiga flame sensor membaca kondisi lingkungan secara terus-menerus.

- Sensor kiri menggunakan GPIO 33.
- Sensor tengah menggunakan GPIO 32.
- Sensor kanan menggunakan GPIO 34.

Ketika sensor mendeteksi api, sistem membaca sinyal LOW sebagai indikasi adanya api.

### 3. Indikator LED

LED akan berkedip sesuai dengan zona sensor yang mendeteksi api.

| Zona Terdeteksi | LED Indikator |
|---|---|
| Kiri | Merah |
| Tengah | Kuning |
| Kanan | Hijau |

### 4. Alarm Buzzer

Ketika api terdeteksi, buzzer akan berbunyi sebagai tanda peringatan. Buzzer dapat dimatikan sementara melalui tombol **Mute Buzzer** pada aplikasi Blynk.

### 5. Pemadaman Otomatis

Ketika api terdeteksi dan memenuhi jeda validasi selama 50 milidetik, ESP32 akan mengaktifkan relay untuk menyalakan pompa air mini.

Pompa akan menyemprotkan air melalui selang untuk membantu proses pemadaman.

Pengaturan waktu pompa:
- Pemadaman otomatis maksimal 20 detik.
- Jeda istirahat pompa selama 3 detik.
- Pengoperasian pompa manual maksimal 10 detik.

### 6. Notifikasi Blynk IoT

ESP32 mengirimkan informasi kondisi sensor ke platform Blynk.

Apabila api terdeteksi pada zona tertentu, sistem akan mengirimkan notifikasi ke smartphone pengguna.

Notifikasi dibedakan menjadi tiga zona:
- Api terdeteksi di KIRI.
- Api terdeteksi di TENGAH.
- Api terdeteksi di KANAN.

### 7. Pemantauan dan Kontrol Jarak Jauh

Melalui aplikasi Blynk, pengguna dapat:

- Memantau kondisi ketiga sensor api.
- Melihat status pompa air.
- Melihat informasi kondisi sistem.
- Mengaktifkan atau menonaktifkan Mute Buzzer.
- Mengaktifkan pompa air secara manual.

### 🔄 Alur Kerja Singkat

```text
       ESP32 AKTIF
            |
            v
    Membaca Flame Sensor
            |
            v
       Api Terdeteksi?
         /       \
       TIDAK      YA
         |         |
         v         v
     Sistem     LED Berkedip
      Aman       + Buzzer
                   |
                   v
             Aktifkan Relay
                   |
                   v
               Pompa Air
                   |
                   v
           Kirim Data ke Blynk
                   |
                   v
           Notifikasi Smartphone
```

---

## 📱 Platform dan Teknologi

| Teknologi | Kegunaan |
|---|---|
| ESP32 DevKit V1 | Mikrokontroler utama |
| Arduino IDE | Pemrograman ESP32 |
| Blynk IoT | Monitoring dan kontrol jarak jauh |
| Wi-Fi | Komunikasi internet |
| Flame Sensor | Mendeteksi keberadaan api |
| Relay | Mengendalikan pompa air |
| LED dan Buzzer | Sistem peringatan |


## 🎥 Video Tutorial

Dokumentasi proses pembuatan proyek tersedia melalui YouTube.

**Channel:** Perspective Legacy

**Video:** Tutorial Membuat Sistem Pendeteksi Kebakaran dan Pemadam Otomatis Berbasis ESP32 oleh Kelompok 3.

🔗 [Kunjungi Channel YouTube Perspective Legacy](https://www.youtube.com/@whoismeesz)
---

