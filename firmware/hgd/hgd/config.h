// config.h - pin, konstanta waktu, dan threshold firmware HGD.
// Nilai dan alasannya ada di alur-program-hgd.md Bagian 3 (nama dokumen -> kode: Bagian 1.4a).
// Ubah nilai di sini saja; berkas lain hanya membaca.
#pragma once
#include <Arduino.h>

// ---------------- Versi ----------------
// Dicetak saat boot dan oleh perintah p, supaya jelas build mana yang ada di papan. Naikkan setiap
// kali perilaku firmware berubah. 1.0.0 = versi UTS (27 Okt. 2026).
#define FW_VERSION "1.4.0"

// ---------------- Pin (desain-pcb-hgd.md Bagian 2) ----------------
const uint8_t PIN_BUTTON = 25;   // tombol ke GND, INPUT_PULLUP, interrupt FALLING
const uint8_t PIN_LED    = 27;   // LED status D1 lewat R1 220 ohm
const uint8_t PIN_HX_DT  = 18;   // HX711 DT (data), masukan
const uint8_t PIN_HX_SCK = 19;   // HX711 SCK (clock), keluaran bit-bang
const uint8_t PIN_SDA    = 21;   // I2C ke sisi LV level shifter SAJA
const uint8_t PIN_SCL    = 22;   // PERINGATAN: 5 V langsung ke GPIO21/22 dapat merusak ESP32

// ---------------- Komunikasi ----------------
const uint32_t BAUD   = 115200;
const uint32_t I2C_HZ = 100000;
const uint8_t  LCD_ADDR = 0x27;  // alamat backpack PCF8574T (uji U4)

// ---------------- Tombol ----------------
const uint32_t DEBOUNCE_MS         = 50;     // abaikan tepi berikutnya selama ini (debounce di ISR)
const uint32_t HOLD_MS             = 1500;   // tekan selama ini = TAHAN (RESTART pengawas)
const uint32_t FORCE_RESET_MS      = 15000;  // tahan selama ini di state apa pun = reset total
const uint32_t FORCE_RESET_SHOW_MS = 3000;   // mulai tampilkan hitung mundur reset total

// ---------------- Percobaan dan sesi ----------------
const uint32_t GRIP_MIN_MS        = 3000;  // dilepas sebelum ini = dilepas terlalu awal
const uint32_t GRIP_MAX_MS        = 5000;  // batas paksa (force-stop)
const uint8_t  TRIALS_PER_SESSION = 3;
const uint32_t REST_S             = 60;    // istirahat antar percobaan (detik)

// ---------------- Sensor HX711 ----------------
const float    THRESHOLD_ONSET_KG  = 1.0f;     // E1: onset, dilepas-awal, lepas di REST, dan penjaga nol
                                                // di READY/GRIP fase 1 (+1 kg = masih digenggam, -1 kg = nol salah)
const float    THRESHOLD_STABLE_KG = 0.5f;     // E2: selisih maks-min buffer untuk plateau
const uint8_t  BUF_SIZE            = 5;        // sampel buffer plateau
const uint8_t  TARE_SAMPLES        = 10;       // tare = rata-rata 10 sampel (~1 s pada 10 SPS)
// Sebaran (maks - min) 10 sampel tare lebih dari ini = alat tersentuh/bergerak saat tare:
// tare diulang otomatis. 400 counts ~ 9 g (skala kalibrasi). Sebaran normal terukur 48-136 counts, sampai 192 tepat
// setelah percobaan (langkah 3-7). Langkah 8: diturunkan dari 1000 karena tare bersebaran 585 counts
// (tangan masih dekat alat) lolos dan menggeser nol ~0,05 kg.
const int32_t  TARE_MAX_SPREAD     = 400;
// Sampel pertama setelah HX711 menyala belum stabil: tare pertama gagal di tiga boot berturut-turut
// (sebaran 941-2019 counts, ulangannya 62-97). Sebanyak ini sampel awal dibuang (~0,5 s).
const uint8_t  BOOT_SKIP_SAMPLES   = 5;
// Jendela offset tare (langkah 8c): |offset - OFFSET_EXPECTED| > OFFSET_WINDOW = READING_INVALID
// (load cell tidak terhubung dengan benar). KEDUANYA KHUSUS UNIT INI (ketidakseimbangan jembatan
// CZL 601 yang terpasang) dan harus diukur ulang bila load cell, kabel, HX711, atau spacer diganti.
// Terukur -43708 pada susunan tekan telapak (4 Des. 2026, dijepit di meja, tanpa tas dan sling);
// sebelum spacer dipasang -38700 s.d. -40800. Dengan E- terputus offset terukur ~+500.
const int32_t  OFFSET_EXPECTED     = -43700;
const int32_t  OFFSET_WINDOW       = 20000;
// Langkah 8d: offset di luar jendela mula-mula diperlakukan seperti tare terganggu (tangan di load
// cell: tare diulang, layar "Nol ulang: lepas"). Baru bila di luar jendela TERUS-MENERUS selama ini
// -> READING_INVALID (E- terputus tetap ~+500 di setiap ulangan, jadi tetap tertangkap). Berbasis
// waktu: 3 tare hanya ~1,7 s, terlalu singkat untuk tangan yang bertumpu sebentar.
const uint32_t OFFSET_BAD_MS       = 10000;
// Tanda minus (2 Des. 2026): pada susunan tekan telapak, tekanan ke bawah di ujung bebas membuat
// hitungan HX711 turun (ke atas naik). Skala negatif membalik tanda supaya tekanan ke bawah = kg positif.
// Besarnya hasil kalibrasi 4 Des. 2026: regresi linier 6 titik (0-6 kg), dua seri naik-turun,
// R2 = 0,99999 (Bagian 8.10). Nilai lama -53687 hanya hitungan dari 2,0 mV/V di datasheet.
// KHUSUS UNIT INI: kalibrasi ulang bila load cell, HX711, atau spacer dilepas atau diganti.
const float    SCALE_COUNTS_PER_KG = -42192.0f;
const int32_t  ADC_MAX             = 8388607;  // skala penuh ADC 24 bit bertanda
const float    SATURATION_FRACTION = 0.95f;    // |raw| >= 0,95 x ADC_MAX = saturasi
const uint32_t HX711_TIMEOUT_MS    = 1000;     // tanpa sampel baru selama ini = HX711_TIMEOUT
const uint8_t  SAME_RAW_N          = 10;       // 10 raw identik berturut-turut = READING_INVALID (cadangan)
// Jarak antarsampel terlalu pendek = DT tertahan LOW (mis. SCK tercabut), bukan data asli.
// HANYA berlaku pada 10 SPS: HX711 sehat memberi sampel tiap ~85 ms (terukur 11,6 sampel/s), dan
// setelah dibaca DT naik HIGH sampai konversi berikutnya. Laju modul tetap 10 SPS (pin RATE di
// papan; 80 SPS butuh ubah resistor), jadi nilai ini tidak berubah tanpa ubah perangkat keras.
// Butuh SHORT_GAP_N jarak pendek BERTURUT-TURUT, bukan satu: satu baca yang terlambat (loop sibuk
// menulis LCD, maks. ~28 ms) memperpendek jarak berikutnya, dan mulai langkah 8 galat palsu terkunci.
const uint32_t SAMPLE_MIN_GAP_MS   = 40;       // jarak < ini dihitung "pendek" (normal ~85 ms)
const uint8_t  SHORT_GAP_N         = 3;        // 3 jarak pendek berturut-turut = READING_INVALID
const float    MIN_FORCE_KG        = 0.0f;     // ref harus > nilai ini
// Batas susunan tekan telapak, BUKAN kapasitas load cell (80 kg). Yang paling lemah adalah Spacer A
// (PLA) di tepi meja: load cell bekerja sebagai tuas (96 mm : 16 mm), jadi tepi meja menahan 7x gaya
// telapak. Dengan kuat tekan PLA 40 MPa (angka umum, belum diuji) dan faktor keamanan 3 batasnya
// ~43 kg, dibulatkan ke bawah (protokol-kalibrasi-hgd.md pers. 5-9). Dicek live di GRIP.
// PERINGATAN: firmware hanya memberi tanda galat, tidak bisa menghentikan tekanan.
const float    MAX_FORCE_KG        = 40.0f;
// Perintah x: skala dibagi ini sampai tare berikutnya. Dibagi 40 = kg terbaca 40x lebih
// besar, jadi tekanan sedikit di atas 1 kg sudah terbaca > 40 kg (MAX_FORCE_KG).
const float    DEMO_SCALE_DIV      = 40.0f;

// ---------------- Tampilan dan LED ----------------
const uint32_t LCD_REFRESH_MS      = 500;   // aturan modul praktikum: maks. 2 redraw per detik
const uint32_t LCD_RESYNC_MS       = 2000;  // langkah 11: tiap 2 s urutan sinkron ulang LCD + kirim ulang penuh
const uint32_t LCD_RESYNC_STEP_MS  = 5;     // jeda antarlangkah urutan sinkron ulang (datasheet: > 4,1 ms)
const uint32_t SAVE_FAILED_PAGE_MS = 3000;  // ganti halaman layar SAVE_FAILED
const uint32_t SUMMARY_PAGE_MS     = 2000;  // SUMMARY tersimpan: "Tersimpan S12" <-> "Tekan: RESTART"
const uint32_t FAULT_PAGE_MS       = 2000;  // FAULT baris 2: "RAW ..." <-> "Tahan tmbl=ulang" (REST: "Tahan = lanjut")
const uint32_t LED_BLINK_MS        = 250;   // selang ganti nyala/mati kedip restart (2 Hz)
const uint32_t LED_BLINK_TOTAL_MS  = 5000;  // lama kedip restart di READY
// Kedip alarm galat (ERROR, GAGALSIMPAN): ganti nyala/mati tiap 100 ms (5 Hz), terus sampai keluar
// dari state galat. Lebih cepat dari kedip restart (2 Hz) supaya keduanya bisa dibedakan. Gunanya:
// penggenggam yang tidak melihat layar "ERR:..." atau "GAGAL SIMPAN" tetap tahu ada masalah
// (alat tidak punya buzzer).
const uint32_t LED_ALARM_MS        = 100;

// ---------------- Logging serial ----------------
// E5: batas tunggu ACK dari logger.py = 10x balasan terlama, tidak kurang dari 500 ms.
// Langkah 10, logger.py asli di laptop ini, 4 x 100 baris (perintah u): 400/400 ACK, terlama 33,3 ms,
// rata-rata ~5 ms -> 10x = 333 ms -> 500 ms. Dengan kirim ulang sekali, logger.py yang mati
// terdeteksi dalam ~1 s (serial_log.cpp: kelompok ringkasan berhenti setelah baris pertama gagal).
// Ukur ulang (perintah u) bila laptop atau kabel USB berganti.
const uint32_t ACK_TIMEOUT_MS = 500;
// Buffer kirim serial (byte). Tanpa ini Serial.print() langsung mengisi FIFO UART 128 byte dan
// MENUNGGU bila FIFO penuh. Saat keluar GRIP satu putaran mencetak ~200 byte (baris G, [GRIP],
// [COMPUTE], penanda M), jadi bisa tertahan ~6 ms. Dengan 1024 byte print hanya menyalin ke RAM.
const size_t SERIAL_TX_BUF = 1024;

// ---------------- Saklar build ----------------
// 1 = perintah serial satu huruf aktif: t (tare), p (cetak nilai), x (skala demo), s (simulasi
// saturasi), u (uji ACK), r (baris rusak), w (uji watchdog); lihat serialCmd() di hgd.ino.
// 0 = semua perintah itu diabaikan.
#define DEBUG_CMD 1
// 1 = perintah khusus pengujian ikut aktif: u (uji ACK), r (baris rusak), w (loop() sengaja macet).
// 0 = build akhir (sejak uji watchdog dan uji ACK terakhir, 4 Des. 2026): huruf w yang tak sengaja
// terketik di konsol logger.py me-reset alat di tengah sesi. t, p, x, s tetap aktif untuk demo.
// Ubah ke 1 hanya bila uji u, r, w perlu diulang.
#define DEBUG_TEST_CMD 0
// 1 = tiap sampel HX711 selama GRIP dikirim sebagai baris G tanpa ACK (rekaman genggaman, langkah
// 10c). 0 = hanya penanda M per upaya (tetap dengan ACK). Beban serial ~400 byte/s (~3,5 % dari
// 115200 baud), Bagian 9.6.
#define LOG_RAW 1
