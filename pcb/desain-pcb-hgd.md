---
title: Desain PCB dan Skema - Hand Grip Dynamometer

---

# Desain PCB dan Skema - Hand Grip Dynamometer (v12)
**Proyek akhir - embedded system**

> Skema dan PCB (skema termasuk): komponen, alokasi pin, rantai sinyal, load cell, catu daya, keputusan catu LCD, wiring antarmodul, PCB `hgd-v1` (KiCad), netlist, usulan penempatan, pemeriksaan load cell, dan status akhir. Berkas netlist dan daftar komponen: `pcb_netlist.xlsx`; berkas KiCad: [kicad/](kicad/README.md); PDF skema: [kicad/pdf/skema-hgd-v1.pdf](kicad/pdf/skema-hgd-v1.pdf); gambar penempatan: [gambar/penempatan-pcb-hgd.svg](gambar/penempatan-pcb-hgd.svg); tangkapan ERC, DRC, Assign Footprints, dan render papan di [gambar/](gambar/); log langkah KiCad: [log-kerja-kicad-hgd.md](log-kerja-kicad-hgd.md). Firmware ada di [alur-program-hgd.md](../firmware/alur-program-hgd.md); induk: [catatan-proyek-hgd.md](../catatan-proyek-hgd.md).

---

## 1. Komponen
| Komponen | Tipe | Peran | Status |
|----------|------|-------|--------|
| Mikrokontroler | ESP32 DevKit V1 30 pin (chip ESP32-D0WD-V3 rev v3.1, flash 4 MB, tanpa PSRAM) | Firmware, state machine | ✔ ada; loopback pin lolos 8 Okt. 2026 |
| Load cell | CZL 601 80 kg, straight-bar, jembatan penuh, 2,0 ±0,2 mV/V | Sensor gaya | ✔ diterima; 130 x 28 x 21,5 mm; resistansi lolos (10 Okt. 2026) |
| Penguat + ADC | Modul HX711 (papan XFW-HX711), kanal A, gain 128, 10 SPS | Digitalisasi | ✔ ada; merespons dan lolos uji noise E1 (15 Okt. 2026); 24 x 15,6 mm terukur |
| Tampilan | LCD 16x2 HS1602A + backpack I2C (PCF8574T, alamat 0x27) | Teks per state | ✔ ada; alamat 0x27 terbaca (U4) |
| Penggeser level | Modul level shifter dua arah 4 kanal berbasis MOSFET BSS138 | SDA/SCL 5 V (LCD) ↔ 3,3 V (ESP32) | ✔ sudah tiba; jarak baris header 10,16 mm (jangka sorong) |
| Indikator | LED 5 mm + R1 **220 ohm** | Sinyal "sedang direkam" | ✔ dari komponen tim; terpasang di PCB 2 Des. 2026 |
| Indikator daya | LED merah 3 mm (D2) + R2 **220 ohm** dari +3V3 | Menyala selama papan berdaya, tidak bergantung firmware | ✔ di skema dan PCB; diuji di breadboard (17 Okt. 2026) |
| Input | Tactile push button 6 x 6 mm, batang 13 mm, 1 buah | START, NEXT, RESTART | ✔ tombol 6 x 6 versi pendek dari stok lab, terpasang di PCB 2 Des. 2026; ditekan lewat baut atau ujung plastik pulpen karena tidak mencapai lubang lid |
| PCB | `hgd-v1` (KiCad), dua lapis, 80 x 55 mm | Dudukan DevKit, modul, tombol, LED | ✔ **v1 selesai, disetujui; Gerber Revision 2 (12 Nov. 2026) dikumpulkan dan diteruskan ke pabrik PCB; papan tiba 25 Nov. 2026, papan nomor 1 disolder 2 Des. 2026 (3V3 3,29 V, VIN 5,0 V) dan dipakai sampai demo UAS 16 Des. 2026**; versi akhir 26 Okt. 2026 (judul "Digital Hand Grip Dynamometer", belokan 45°, via dijauhkan dari tepi), direvisi 12 Nov. 2026 (garis silkscreen footprint dirapikan, D2 digeser 0,52 mm): ERC 0 error, DRC 0 error, breadboard sama dengan skema, Gerber dicek di JLCDFM (Bagian 8) |
| Housing grip | Tekan telapak tanpa pelat (sejak 18 Nov. 2026): Spacer A, Spacer B, Clamp_Pad (PLA) + flange bolt M6 x 25 | Mekanik | ✔ dicetak 24 Nov. 2026, dirakit 2 Des. 2026 |

Daya hanya dari USB; **tanpa baterai** (keputusan 15 Okt. 2026).

---

## 2. Alokasi pin ✔ (loopback 8 Okt. 2026)
| Sinyal | GPIO | Pin header DevKit (U2) | Antarmuka | Catatan |
|--------|------|------------------------|-----------|---------|
| Tombol | GPIO 25 | 23 | Input, interrupt FALLING, pull-up internal | Satu tombol untuk semua fungsi |
| LED | GPIO 27 | 25 | Output digital | Via R1 220 ohm (≈ 6 mA pada Vf 2,0 V) |
| HX711 DT | GPIO 18 | 9 | Input (bit-bang) | Aman di WROOM dan WROVER |
| HX711 SCK | GPIO 19 | 10 | Output (bit-bang) | Idem |
| LCD SDA (sisi 3,3 V) | GPIO 21 | 11 | I2C, lewat level shifter | `Wire.begin(21, 22)` ditulis eksplisit |
| LCD SCL (sisi 3,3 V) | GPIO 22 | 14 | I2C, lewat level shifter | Alamat 0x27 (✔ U4) |
| 3V3 | - | 1 | Catu | HX711, sisi LV level shifter |
| VIN (5 V USB) | - | 30 | Catu | LCD dan sisi HV level shifter |
| GND | - | 2 dan 29 | Ground | Keduanya disambung |

> Nomor pin header mengikuti footprint U2 (pin 1 = 3V3, pin 15 = D23, pin 16 = EN, pin 30 = VIN). Pin yang **tidak dipakai** dan dihindari: GPIO 16/17 (PSRAM pada WROVER), strapping (0, 2, 5, 12, 15), input-only (34-39) untuk keluaran.

---

## 3. Rantai sinyal
```
Gaya genggam
   │  telapak menekan ujung bebas load cell (lewat Spacer B); ujung tetap dijepit ke meja
   ▼
Load cell CZL 601  ── 4 kabel: eksitasi (hitam, putih), sinyal (merah, hijau)
   │  tegangan diferensial: ≈ 0,083 mV/kg pada eksitasi 3,3 V
   ▼
HX711 (3,3 V) ── gain 128, ADC 24 bit, 10 SPS, keluaran serial DT/SCK
   ▼
ESP32  ── (raw − offset) / skala = kg ── state machine
   ├──► level shifter ──► LCD (I2C, 5 V)
   ├──► LED
   ├──◄ Tombol
   └──► USB-Serial ──► logger.py ──► CSV   (ACK kembali)
```

---

## 4. Load cell ✔ (diperiksa 10 Okt. 2026)
| Pemeriksaan | Hasil |
|-------------|-------|
| Dimensi | 130 x 28 x 21,5 mm (lebar 28 mm menyelesaikan beda 28 vs 30 mm) |
| Kabel | 4 kabel: merah, hitam, putih, hijau |
| Resistansi (multimeter, rentang 2k) | hitam-putih 393 ohm; merah-hijau 347 ohm; pasangan silang 260-306 ohm. Dua kali pengukuran, sama |
| Perbandingan datasheet | masukan 401 ±10 ohm (terukur 393 ✔), keluaran 350 ±5 ohm (terukur 347 ✔) |
| **Pemetaan warna** | **Eksitasi = hitam dan putih; sinyal = merah dan hijau**. Berbeda dari datasheet (merah/hitam eksitasi). Penyambungan memakai pemetaan terukur ini, bukan warna datasheet |
| Polaritas E+/E−, S+/S− | Tertukar hanya membalik tanda; sketsa `uji_bench_hgd` punya perintah `n` untuk membalik tanda. Yang terpasang: hitam E+, putih E−, hijau A+, merah A− |
| Noise diam (E1, 15 Okt. 2026) | σ = 38,2 counts = 0,0007 kg; peak-to-peak 206 counts = 0,004 kg (706 sampel / 60 s). Rinci di Bagian 7 di [alur-program-hgd.md](../firmware/alur-program-hgd.md) |
| Penyimpanan | Kotak kedap udara, bungkus gelembung (sisi gelembung ke sel), silika gel di luar bungkus, laci bawah lemari; jauh dari kulkas; kabel diberi label (selotip kertas), ujung telanjang ditutup isolasi PVC atau selongsong susut |

---

## 5. Catu daya
| Rail | Tegangan | Sumber | Beban |
|------|----------|--------|-------|
| +3V3 | 3,3 V (✔ terukur 3,26-3,34 V) | Regulator papan ESP32 dari USB | ESP32, HX711, sisi LV level shifter, C1, C2 |
| +5V | 5 V (✔ VIN terukur 4,98-5,08 V; 4,93 V di backpack) | VIN papan (USB) | LCD + backpack, sisi HV level shifter, C3, C4 |

- Papan dicatu dari USB saja; tidak ada baterai dan tidak ada catu luar yang disambung ke `VIN` bersamaan dengan USB.
- Estimasi arus: tipikal ≈ 117 mA, puncak ≈ 540 mA (didominasi lonjakan WiFi TX, yang tidak aktif pada jalur logging inti); margin terhadap regulator 1 A. LED kini ≈ 6 mA (R1 220 ohm), bukan 15 mA; LED daya D2 menambah ≈ 6 mA tetap ((3,3 − 2,0) / 220). Diverifikasi di uji S3 (24 Okt. 2026, Bagian 5.1): D2 terukur 6,7 mA, beban luar total 43,5 mA diam / 44,3 mA puncak, total dari USB ≈ 100-150 mA (dengan estimasi papan DevKit).
- Eksitasi load cell diturunkan dari catu HX711 (E+ = AVDD). Pengukuran bersifat **rasiometrik**, jadi jumlah counts per kg praktis sama pada 5 V dan 3,3 V; yang berubah adalah noise relatif. Pada 3,3 V noise terukur σ ≈ 0,7 g (E1), jauh di bawah kebutuhan.
### 5.1 Arus tiap rail, terukur (uji S3, 24 Okt. 2026)
Langkah lengkap untuk mengulang pengukuran: [protokol-arus-rail-hgd.md](../pengukuran/protokol-arus-rail-hgd.md). Multimeter digital, arus DC lewat jack mA, dipasang **seri menggantikan kabel catu** tiap beban (kabel dicabut saat USB tidak tersambung; pemutusan dicek dengan uji kontinuitas sebelum dinyalakan). Rentang 200 mA, kecuali B2 pada rentang 2 mA. Rentang 2 mA terlalu kecil untuk LCD (26 mA): meter menampilkan lewat batas dan tegangan jatuh di meter membuat LCD tidak bekerja. Firmware UTS final (core 3.3.11), catu USB laptop.

- **Diam**: `SIAP` ("Tekan tmbl START"), tare selesai, kedip restart sudah berhenti, alat tidak disentuh.
- **Puncak**: `GENGGAM` dengan genggaman stabil (LED D1 menyala, "Lepas ok"): semua beban aktif bersamaan. Tanpa Wi-Fi/Bluetooth dan tanpa motor, ini keadaan beban tertinggi alat.

| Rail / beban | Isi | Diam (mA) | Puncak (mA) | Sumber |
|---|---|---|---|---|
| A1: +3V3 | LED daya D2 + R2 220 Ω | 6,7 | 6,7 | terukur (puncak sama: D2 langsung dari 3V3) |
| A2: +3V3 | HX711 + eksitasi load cell, sisi LV level shifter | 10,4 | 10,4 | terukur |
| B1: +5V (VIN) | LCD 1602 + backpack PCF8574 (lampu latar) | 26,4 | 27,0 | terukur (puncak berkedip 26,0-27,0: pembaruan layar saat menggenggam) |
| B2: +5V (VIN) | sisi HV level shifter (pull-up 10 kΩ) | < 0,01 | 0,1-0,2 | terukur, rentang 2 mA (arus hanya saat jalur I2C rendah) |
| **Beban luar total** | A1 + A2 + B1 + B2 | **43,5** | **44,3** | terukur |
| Papan DevKit sendiri | ESP32 tanpa radio, CP2102, regulator 3,3 V, LED daya papan; D1 (≈ 6 mA) saat puncak | ≈ 55-105 | ≈ 61-111 | **estimasi**: ESP32 30-68 mA (datasheet ESP32 series, Modem-sleep 240 MHz dual-core, radio mati); CP2102 dan regulator = nilai tipikal, datasheet keduanya tidak ada di repo. Tidak dapat diukur tanpa memutus jalur 5 V USB |
| **Total dari USB** | terukur + estimasi | **≈ 100-150** (tipikal ≈ 115-120) | **≈ 105-155** | |
| S3 (proposal) | | rata-rata ≤ 150 | puncak ≤ 600 | memenuhi |
| Estimasi di atas | | 117 | 540 | puncak 540 mA berasal dari lonjakan Wi-Fi TX, yang tidak dipakai firmware |

- Beban luar praktis sama pada keadaan diam dan puncak, karena tidak ada beban di breadboard yang dinyalakan-dimatikan firmware; LED D1 (GPIO27) menarik arus dari 3V3 di dalam DevKit, bukan dari rail breadboard.
- Batas metode: multimeter memperbarui tampilan ≈ 2-3 kali per detik, jadi lonjakan singkat (mis. saat dinyalakan) tidak tertangkap. Tukar probe merah/hitam hanya membalik tanda (−), bukan besarnya.
- **Wiring breadboard yang terlihat saat pengukuran:** beban 3,3 V diberi dua kabel dari pin 3V3 DevKit (rail atas: D2; rail bawah: HX711 dan sisi LV), LCD (VCC backpack) dan sisi HV diberi kabel langsung dari pin VIN. Secara listrik sama dengan net +3V3 dan +5V di skema (tidak ada perbedaan untuk R8). Kapasitor: saat pengukuran keempatnya masih di 3V3; C3 dan C4 dipindah ke +5V sesudahnya (Bagian 6). Kapasitor tidak menarik arus DC, jadi hasil di atas tetap berlaku.

- Decoupling: C1 100 nF keramik + C2 10 µF elektrolit di +3V3 dekat J1 (HX711); C3 10 µF elektrolit + C4 100 nF keramik di +5V dekat J2 (LCD). Elektrolit: + ke rail.

---

## 6. Keputusan catu LCD ✔ (15 Okt. 2026)
Aturan keputusan v1 (ukur dulu, baru putuskan) sudah dijalankan:

| Langkah | Hasil ukur | Keputusan |
|---------|-----------|-----------|
| 1 | Alamat 0x27 (U4). Dengan backpack di VIN: SDA dan SCL diam di **4,93 V** (U5) | Pull-up backpack terhubung ke VCC 5 V |
| 2b | Backpack di 3V3: tulisan hampir tidak tampak walau trimpot kontras diputar ±135° searah jarum jam (mentok) | LCD HS1602A butuh 4,9-5,1 V (DS-LCD1); 3,3 V tidak cukup |
| 2a (dipilih) | - | **LCD dan backpack dari VIN (5 V), SDA/SCL lewat level shifter dua arah 4 kanal (BSS138)**. Dua kanal dipakai (HV1/LV1 = SDA, HV2/LV2 = SCL); kanal 3-4 kosong |

> **Risiko kerusakan:** 4,93 V langsung ke GPIO 21/22 melebihi batas mutlak ESP32 (sekitar 3,6 V). Pada PCB, SDA/SCL ESP32 hanya tersambung ke sisi LV.

**Hitungan pull-up I2C ✔ (17 Okt. 2026, terukur dengan multimeter, catu mati).** Shifter membagi bus menjadi dua segmen:

| Segmen | Pull-up | Gabungan | Batas 1-11,8 kΩ |
|---|---|---|---|
| LV: GPIO21/22 ↔ LV1/LV2 (3,3 V) | Shifter 9,86 kΩ (+ internal ESP32 ≈ 45 kΩ bila aktif) | 9,86 kΩ (≈ 8,1 kΩ) | ✔ |
| HV: HV1/HV2 ↔ backpack (5 V) | Shifter 9,90 kΩ ‖ backpack 4,67 kΩ | 3,17 kΩ (≈ 1,6 mA pada 4,93 V) | ✔ |

Semua pull-up milik modul; **PCB tanpa pull-up tambahan**. Rincian di DS-LLS1 dan DS-I2C1. Shifter yang sudah disolder: LV1/LV2 = 3,26 V, HV1/HV2 = 4,98 V saat dicatu tanpa LCD. **Uji breadboard 17 Okt. 2026 dengan wiring sesuai skema (termasuk D2/R2): LCD bekerja lewat level shifter dan menampilkan data HX711; D2 menyala dengan R2 220 ohm, terang cukup. Tidak ada perbedaan breadboard dan skema.** Koreksi 24 Okt. 2026: kapasitor berbeda. Di breadboard keempatnya ada di +3V3, padahal C3 dan C4 di skema ada di +5V. Sudah dipindah sesuai skema dan dicek (kaki di 3V3: 3,25 V, kaki di VIN: 4,95 V); gambar wiring di Bagian 2.1 [protokol-arus-rail-hgd.md](../pengukuran/protokol-arus-rail-hgd.md).

Alternatif yang dibahas dan tidak dipakai: penggeser level dari MOSFET 2N7000 THT (V_GS(th) 0,8-3 V, R_DS(on) hanya dijamin pada 4,5 V; datasheet Microchip disimpan di Project), atau melepas pull-up backpack. Modul BSS138 dipilih karena sudah jadi, murah, dan dua arah.

---

## 7. Wiring antarmodul
Semua modul dicolok ke **soket betina** di sisi bawah PCB (Bagian 8).

| Soket | Pin | Ke | Sinyal |
|-------|-----|----|--------|
| J1 (1x4) | 1 GND, 2 DT, 3 SCK, 4 VCC | Modul HX711, **dicolok langsung** (tanpa kabel) | GPIO18, GPIO19, +3V3 |
| J2 (1x4) | 1 GND, 2 VCC, 3 SDA, 4 SCL | Backpack LCD lewat kabel jumper F-M | +5V, SDA/SCL sisi 5 V |
| J3 (1x6, LV) | 1 LV1, 2 LV2, 3 LV, 4 GND, 5 LV3, 6 LV4 | Level shifter sisi LV | SDA (GPIO21), SCL (GPIO22), +3V3 |
| J4 (1x6, HV) | 1 HV1, 2 HV2, 3 HV, 4 GND, 5 HV3, 6 HV4 | Level shifter sisi HV | SDA ke J2.3, SCL ke J2.4, +5V |
| Load cell | Terminal HX711 (E+, E−, A−, A+) | Kabel 4 inti load cell | Dipetakan sesuai Bagian 4 |

- **HX711 langsung di J1:** menghilangkan pembacaan bergeser bit akibat jumper DT/SCK longgar yang merusak percobaan E1 pertama.
- **Urutan pin J1** mengikuti urutan modul (GND, DT, SCK, VCC); cocok dengan silkscreen XFW-HX711 (modul terpasang dan bekerja di papan nomor 1, 2 Des. 2026).
- **Soket tidak berkunci:** modul shifter yang terpasang terbalik 180° memberi 5 V ke sisi LV (dan ke GPIO). Tandai pin 1 dan sisi HV/LV di silkscreen sisi bawah (B.Silkscreen).
- LCD berada di tutup housing, jadi tetap memakai kabel (panjang ke PCB minimum 90 mm; lihat [desain-housing-elektronik.md](../housing-elektronik/desain-housing-elektronik.md)).

---

## 8. PCB `hgd-v1` (KiCad) ✔ v1 selesai, disetujui (Revision 2, 12 Nov. 2026)

**Status v1 (17 Okt. 2026; versi akhir 26 Okt. 2026; revisi 12 Nov. 2026).** Skema dan PCB versi 1 selesai dan diverifikasi; disetujui, Gerber Revision 2 dikumpulkan 12 Nov. 2026 dan diteruskan ke pabrik. Perubahan sesudah 17 Okt.: **18-19 Okt. 2026** teks silkscreen tim (sisi atas dan bawah) menjadi "Kelompok 01 / Digital Hand Grip / Dynamometer" (sama dengan judul proposal) dan judul skema dan papan menjadi "Digital Hand Grip Dynamometer" (skema hanya berubah di title block; rangkaian dan netlist sama). **26 Okt. 2026** tiga belokan siku (90°) di tengah jalur dibuat 45° dan beberapa via digeser menjauhi tepi papan setelah dicek di JLCDFM, DRC diulang, Gerber diekspor; stackup papan diisi (FR4 1,6 mm, inti 1,51 mm, tembaga 35 µm, solder mask 10 µm). Posisi semua footprint tetap; dibanding berkas 17 Okt.: segmen jalur 200 → 186, via 59 → 58 (56 GND + 2 sinyal). **12 Nov. 2026** temuan silkscreen JLCDFM diperbaiki: garis silkscreen footprint pustaka yang terlalu dekat pad dihapus (D1: lingkaran; D2: 2 garis dan 2 busur; R1 dan R2: 2 garis masing-masing). LED daya D2 digeser 0,52 mm ke kanan (pad K x 135,50 → 136,02; pusat badan LED sekarang x −15,0 dari tengah papan, segaris dengan SW1) beserta dua segmen jalur GND 0,5 mm ke katodenya; tiga via jahit GND di tepi bawah digeser (x 128 / 142 / 149 → 125,5 / 137,5 / 146,25; tetap 1,0 mm dari tepi). Uji "beda dari salinan pustaka" (`lib_footprint_mismatch` di Board Setup, `lib_symbol_mismatch` di Schematic Setup) diubah dari warning + pengecualian menjadi *ignore*; alasannya tetap: footprint U2, C2, C3 dan simbol J1-J4, C1, C4, SW1 sengaja disunting. ERC dan DRC ulang 0 error, 0 warning; Gerber diekspor ulang dan dicek di JLCDFM. Jumlah jalur (186), via (58), dan pad sama. **Setelan KiCad langkah demi langkah: Bagian 8.5.**

| Bukti | Hasil |
|---|---|
| ERC skema | 0 error, 0 warning (ulang 12 Nov. 2026); uji `lib_symbol_mismatch` diabaikan sejak 12 Nov. 2026 (simbol J1-J4, C1, C4, SW1 sengaja diubah; sebelumnya 7 pengecualian beralasan, terlihat di tangkapan 26 Okt. 2026: [gambar/erc-skema-hgd-v1.png](gambar/erc-skema-hgd-v1.png)) |
| DRC papan | 0 error, 0 warning, 0 tak tersambung, 0 beda skema (ulang 12 Nov. 2026); uji `lib_footprint_mismatch` diabaikan sejak 12 Nov. 2026 (footprint U2, C2, C3 sengaja disunting di papan; sebelumnya 3 pengecualian beralasan, terlihat di tangkapan 26 Okt.). 5 uji lain diabaikan: courtyard footprint, ujung jalur tidak di tengah via, geometri profil tuning, filter footprint simbol, tipe komponen footprint (26 Okt. 2026; [gambar/drc-pcb-hgd-v1.png](gambar/drc-pcb-hgd-v1.png), [gambar/drc-uji-diabaikan-hgd-v1.png](gambar/drc-uji-diabaikan-hgd-v1.png)) |
| Breadboard = skema | Wiring sesuai skema termasuk D2/R2; LCD bekerja lewat level shifter (17 Okt. 2026). Kapasitor C3/C4 dipindah ke +5V sesuai skema (24 Okt. 2026); gambar wiring di protokol arus rail Bagian 2.1 |
| Gerber + bor | Diekspor ulang 12 Nov. 2026 11:14 (KiCad 10.0.6; sebelumnya 26 Okt. 2026 20:35), Revision 2 (title block papan, tanggal 2026-11-12), 12 berkas dalam `Gerber_Kelompok-01_hgd-v1.zip`: 2 lapis, 1,6 mm, 80 x 55 mm (job file: 80,05 x 55,05 termasuk tebal garis outline); aturan desain di job file: jalur minimum 0,3 mm, jarak pad/jalur 0,2 mm, jarak ke pour 0,5 mm. Dicek di JLCDFM 12 Nov. 2026: 0 sudut tajam, jarak antarjalur minimum 0,2 mm, cincin tembaga 0,25 mm, solder mask dan bor tanpa masalah; silkscreen ke pad 0 temuan (minimum 0,19 mm; 26 Okt.: 5 bahaya + 2 peringatan), tebal garis silkscreen 76 peringatan (Bagian 8.5.8). Dikumpulkan ulang 12 Nov. 2026 (pengumpulan PCB final) dan diteruskan ke pabrik. Disetujui; ZIP di [kicad/gerber/](kicad/gerber/Gerber_Kelompok-01_hgd-v1.zip) |
| Render | Tampak atas dan bawah, papan saja ([atas](gambar/pcb-atas-hgd-v1.png), [bawah](gambar/pcb-bawah-hgd-v1.png)) dan model 3D ([atas](gambar/pcb-3d-atas-hgd-v1.png), [bawah](gambar/pcb-3d-bawah-hgd-v1.png)), dari papan 26 Okt. 2026: D2 dan garis silkscreen footprint masih versi lama |
| Berkas | [kicad/proyek/](kicad/proyek/): proyek (`.kicad_pro`), skema, papan, STEP rakitan (12 Nov. 2026, dari papan Revision 2; tanpa soket 1x15 DevKit, tidak memengaruhi desain housing); PDF skema [kicad/pdf/skema-hgd-v1.pdf](kicad/pdf/skema-hgd-v1.pdf); langkah kerja di [log-kerja-kicad-hgd.md](log-kerja-kicad-hgd.md) |
| Hasil fisik | Disetujui dan dicetak pabrik; papan tiba 25 Nov. 2026, papan nomor 1 disolder 2 Des. 2026 (3V3 3,29 V, VIN 5,0 V); BOM di Bagian 7.1 [catatan proyek](../catatan-proyek-hgd.md) |

### 8.1 Keputusan desain
| Hal | Keputusan | Alasan |
|---|---|---|
| DevKit (U2) | Footprint "ESP32-DEVKIT-V1" (SnapEDA, oleh "Do it"): pitch 2,54 mm, jarak baris 25,4 mm, bor 1,02 mm, pad 1 = 3V3, pad 16 = EN. Dicolok ke dua soket betina 1x15, **di sisi bawah PCB** | Sengaja di bawah: bila di atas, tinggi DevKit + soket membuat tombol tidak cukup menonjol keluar tutup |
| Lubang NPTH footprint U2 | Empat lubang 3 mm bawaan footprint **dihapus** | Tidak dipakai |
| J1-J4 | Soket betina (1x4, 1x4, 1x6, 1x6), sisi bawah | Modul dicolok; bagian yang aus murah |
| C1-C4 | Sisi bawah, dekat soket bebannya | Loop decoupling kecil |
| Sisi atas | SW1, R1, D1, R2, D2 | Komponen yang harus menembus atau terlihat dari tutup |
| D2, R2 | LED daya 3 mm `LED_THT:LED_D3.0mm` + R2 220 ohm (footprint sama dengan R1), dari +3V3 ke GND | Indikator daya yang menyala tanpa firmware (Modul 5 Task 2.5); 3V3 dipakai supaya arus sama dengan D1 |
| SW1 | `Button_Switch_THT:SW_PUSH_6mm_H13mm` | Batang 13 mm mencapai tutup |
| R1 | **220 ohm**, `R_Axial_DIN0207_L6.3mm_D2.5mm_P10.16mm_Horizontal` | ≈ 6 mA pada Vf 2,0 V ((3,3 − 2,0) / 220); terukur 25 Okt. 2026: **4,9 mA** (GPIO27 3,07 V, Vf D1 1,92 V, R1 213 Ω; [hasil-multimeter-hgd.md](../pengukuran/hasil-multimeter-hgd.md)) |
| Kapasitor | C1, C4: `C_Disc_D7.0mm_W2.5mm_P5.00mm`; C2, C3: `CP_Radial_D5.0mm_P2.50mm` | Komponen lab |
| Lapisan | Dua lapis; **pour GND di F.Cu dan B.Cu** (clearance 0,5 mm, lebar minimum 0,25 mm, thermal relief 0,5/0,5 mm, pulau dibuang), dijahit **56 via GND** 0,6/0,3 mm (57 pada 17 Okt. 2026; 56 pada papan akhir 26 Okt. 2026; setelan pour di Bagian 8.5.4) | Jalur balik GND lebar dan pendek (noise dan jatuh tegangan kecil, penting untuk sinyal mikrovolt HX711); perisai di bawah jalur sinyal; thermal relief supaya kaki THT tetap mudah disolder tangan. Area antena bebas pour di kedua lapis |
| Antena | Area antena modul bebas tembaga di kedua lapisan; zona 15 mm di samping dan depan antena bebas tembaga, komponen, dan via | Lihat Bagian 8.4 |

Kredit footprint U2: SnapEDA, "ESP32-DEVKIT-V1" oleh "Do it" (diunduh dari snapeda.com). Diperiksa terhadap papan: pitch, jarak baris, dan posisi pad 1/16 cocok.

### 8.1a Penetapan footprint (Assign Footprints)

Hasil Tools > Assign Footprints di skema `hgd-v1`: 14 simbol, semuanya punya footprint (ditetapkan 17 Okt. 2026, ditangkap ulang 26 Okt. 2026: [gambar/assign-footprint-hgd-v1.png](gambar/assign-footprint-hgd-v1.png)). Semua footprint dari pustaka standar KiCad, kecuali U2 (SnapEDA, Bagian 8.1).

| # | Ref | Nilai | Footprint |
|---|---|---|---|
| 1 | C1 | 100 nF | `Capacitor_THT:C_Disc_D7.0mm_W2.5mm_P5.00mm` |
| 2 | C2 | 10 µF | `Capacitor_THT:CP_Radial_D5.0mm_P2.50mm` |
| 3 | C3 | 10 µF | `Capacitor_THT:CP_Radial_D5.0mm_P2.50mm` |
| 4 | C4 | 100 nF | `Capacitor_THT:C_Disc_D7.0mm_W2.5mm_P5.00mm` |
| 5 | D1 | RED LED | `LED_THT:LED_D5.0mm` |
| 6 | D2 | RED LED | `LED_THT:LED_D3.0mm` |
| 7 | J1 | HX711 01x04_Socket | `Connector_PinSocket_2.54mm:PinSocket_1x04_P2.54mm_Vertical` |
| 8 | J2 | LCD I2C 01x04_Socket | `Connector_PinSocket_2.54mm:PinSocket_1x04_P2.54mm_Vertical` |
| 9 | J3 | LV Conn_01x06_Socket | `Connector_PinSocket_2.54mm:PinSocket_1x06_P2.54mm_Vertical` |
| 10 | J4 | HV Conn_01x06_Socket | `Connector_PinSocket_2.54mm:PinSocket_1x06_P2.54mm_Vertical` |
| 11 | R1 | 220 Ω | `Resistor_THT:R_Axial_DIN0207_L6.3mm_D2.5mm_P10.16mm_Horizontal` |
| 12 | R2 | 220 Ω | `Resistor_THT:R_Axial_DIN0207_L6.3mm_D2.5mm_P10.16mm_Horizontal` |
| 13 | SW1 | SW_Push | `Button_Switch_THT:SW_PUSH_6mm_H13mm` |
| 14 | U2 | ESP32-DEVKIT-V1 | `ESP32-DEVKIT-V1:MODULE_ESP32_DEVKIT_V1` |

Yang tidak ada di daftar ini (tidak punya simbol di skema) dan harus ditambahkan manual ke BOM: dua soket betina 1x15 untuk DevKit, serta modul yang dicolok atau disambung kabel (HX711, LCD + backpack, level shifter, load cell).

### 8.2 Netlist (dari skema KiCad, diperiksa 15 Okt. 2026)
| Net (nama KiCad) | Fungsi | Pin |
|---|---|---|
| +3V3 (`Net-(J1-VCC)`) | Rail 3,3 V | U2.1, J1.4, J3.3 (LV), C1.1, C2.+, R2.1 |
| +5V (`Net-(J2-VCC)`) | Rail 5 V dari VIN | U2.30, J2.2, J4.3 (HV), C3.+, C4.1 |
| GND | Ground bersama | U2.2, U2.29, J1.1, J2.1, J3.4, J4.4, SW1.2, D1.K, D2.K, C1.2, C2.−, C3.−, C4.2 |
| HX_DT (`Net-(J1-DT)`) | GPIO18 | U2.9, J1.2 |
| HX_SCK (`Net-(J1-SCK)`) | GPIO19 | U2.10, J1.3 |
| SDA_3V3 (`Net-(J3-LV1)`) | GPIO21 | U2.11, J3.1 |
| SCL_3V3 (`Net-(J3-LV2)`) | GPIO22 | U2.14, J3.2 |
| SDA_5V (`Net-(J2-SDA)`) | SDA LCD | J4.1 (HV1), J2.3 |
| SCL_5V (`Net-(J2-SCL)`) | SCL LCD | J4.2 (HV2), J2.4 |
| BTN (`Net-(U2-D25)`) | Tombol | U2.23, SW1.1 |
| LED_DRV (`Net-(U2-D27)`) | GPIO27 ke resistor | U2.25, R1.1 |
| LED_A (`Net-(D1-A)`) | Resistor ke anoda | R1.2, D1.A |
| PWR_LED_A (`Net-(D2-A)`) | Resistor ke anoda LED daya | R2.2, D2.A |
| (tidak dipakai) | Kanal 3-4 shifter; pin DevKit lain | J3.5, J3.6, J4.5, J4.6; pin U2 lain diberi tanda no-connect |

ERC 17 Okt. 2026: **0 error, 0 warning**. Pin tak terpakai diberi tanda no-connect, `PWR_FLAG` di GND (daya masuk lewat USB DevKit, yang tidak ada di skema). Tujuh peringatan `lib_symbol_mismatch` dikecualikan dengan sengaja: simbol J1-J4, C1, C4, SW1 sudah diubah (nama pin), dan memperbarui dari pustaka akan menghapus nama pin itu. Sejak 12 Nov. 2026 uji `lib_symbol_mismatch` diatur *ignore* di Schematic Setup, jadi tujuh pengecualian itu tidak diperlukan lagi; ERC ulang 12 Nov.: 0 error, 0 warning.

### 8.3 Pembersihan berkas `hgd-v1.kicad_pcb` sebelum gerber ✔
- ✔ Dua footprint `REF**` PinSocket_1x15 di pad U2 dihapus dari berkas papan (hanya ada di salinan 3D `hgd-v1-verbatim.kicad_pcb`, yang dihapus 27 Okt. 2026).
- ✔ Empat lubang NPTH 3 mm milik footprint U2 dihapus.
- ✔ Edge.Cuts final 80 x 55 mm (109,75; 93) sampai (189,75; 148); lubang H1-H4 di sudut.

### 8.4 Usulan penempatan v2
**Pembaruan 12 Nov. 2026:** gambar disesuaikan dengan papan 12 Nov.: D2, dua segmen jalur ke katode D2, tiga via, dan bentuk pour GND diambil dari berkas papan baru; teks pemeriksaan (DRC, JLCDFM) diperbarui. Garis silkscreen footprint memang tidak digambar di SVG, jadi perbaikan silkscreen tidak terlihat di gambar. **Pembaruan 27 Okt. 2026:** gambar [gambar/penempatan-pcb-hgd.svg](gambar/penempatan-pcb-hgd.svg) kini menunjukkan papan akhir 26 Okt. 2026 dalam tiga panel (gabungan, F.Cu saja, B.Cu saja dengan silkscreen bawah), beserta data papan, hasil DRC dan JLCDFM, dan catatan desain. Dicek terhadap berkas papan: 186 segmen jalur, 58 via, 70 pad, 4 lubang NPTH, dan semua teks silkscreen kedua sisi berada di posisi yang sama dengan berkas. Riwayat: versi gambar sebelumnya menunjukkan PCB `hgd-v1` v1 dari berkas KiCad 17 Okt. 2026 (diperbarui: D2/R2, pour GND kedua lapis, 59 via, silkscreen tim): 80 x 55 mm, lubang H1-H4 Ø3,0 pola 75 x 50 mm, ERC dan DRC 0 error, belum disetujui dan belum dipesan. Teks di gambar diambil dari silkscreen berkas papan (isi, posisi, ukuran, perataan); silkscreen bawah digambar tidak dicerminkan. Gerber dan berkas bor diekspor dan dicek 17 Okt. 2026 (outline 80 x 55, 68 PTH termasuk 2 via, 4 NPTH Ø3,0); belum di repo sampai papan disetujui. **Setelah itu D2 dan R2 ditambahkan** (17 Okt. 2026): D2 K (135,5; 145), A (132,96; 145); R2 pad (119,61; 145) dan (129,77; 145); +3V3 lewat jalur 0,5 mm di x 118,34; teks silkscreen `PWR`. DRC 0 error. Berkas papan [kicad/proyek/hgd-v1.kicad_pcb](kicad/proyek/hgd-v1.kicad_pcb) sudah versi terbaru (17 Okt. 2026; model 3D DevKit tertanam, tanpa jalur lokal). Skema di repo juga terbaru (17 Okt. 2026). **Gerber dan bor diekspor ulang 17 Okt. 2026 19:44** (setelan sama; Revision 1 di job file) dan dicek: outline 80 x 55 mm; 129 PTH (70 kaki komponen termasuk D2/R2, 59 via: 57 GND + 2 sinyal), 4 NPTH Ø3,0; pour GND di kedua lapis, area antena kosong; silkscreen tim ada; tanpa jalur lokal. Dicek di viewer JLCPCB: terdeteksi 2 lapis, 80 x 55 mm, pratinjau sama dengan papan. Belum di repo sampai disetujui.

**Perangkat lunak (17 Okt. 2026):** pemakaian KiCad sebagai pengganti EasyEDA sudah ditanyakan ke tim pengajar dan diizinkan.

**Lubang mounting (keputusan 17 Okt. 2026):** H1-H4 tetap Ø3,0 dengan pusat 2,5 mm dari tepi, pola 75 x 50 mm, sampai ada arahan lain. Alasan: mengikuti pola lubang yang sama dengan PCB LCD dan DevKit, jadi ketiganya memakai ukuran dan jarak lubang yang seragam. Berbeda dari arahan modul (M3 3,2 mm, ≥ 5 mm dari tepi); sisa papan antara lubang dan tepi 1,0 mm, jadi baut jangan dikencangkan berlebihan. Ukuran baut PCB: Ø3,0 cukup untuk M2,5, terlalu sempit untuk M3; baut M2,5 x 14 + mur + ring plat M2,5 dibeli 31 Okt. 2026.

**Silkscreen (17 Okt. 2026, teks tim diubah 18 Okt. 2026):** teks tim di sisi atas (di bawah SW1, bebas pad) dan sisi bawah, sejak 18 Okt. tiga baris "Kelompok 01 / Digital Hand Grip / Dynamometer" (sebelumnya dua baris "Kelompok 01 / Hand Grip Dynamometer"); DRC bersih. Sisi atas juga: SW1, R1, D1, R2, "D2 PWR". Sisi bawah: label soket J1 "HX711 / GND DT SCK 3V3", J2 "GND 5V SDA SCL", J4 "HV 5V (VIN)", J3 "LV 3V3", dan "GND". Pin 1 ditandai pad persegi; LED punya sisi datar (katoda), elektrolit punya tanda +. Label HV/LV mencegah level shifter dicolok terbalik (5 V ke pin ESP32).

**Pour GND (17 Okt. 2026):** F.Cu 2852 mm² (3 bagian), B.Cu 2610 mm² (5 bagian, terpotong jalur); setiap bagian di kedua lapis kena minimal satu via jahit; tidak ada tembaga di area antena. Pada 17 Okt. 2026 satu error DRC dikecualikan: pad 2 U2 (GND) hanya mendapat 1 spoke thermal di B.Cu karena jalur 3V3 lewat 0,55 mm di atasnya serta pad 1 dan 3 di kiri-kanan; pad itu tetap tersambung lewat jalur GND F.Cu ke pad 29 dan pour F.Cu. Pada papan akhir 26 Okt. 2026 pengecualian ini tidak ada lagi di daftar DRC. Skema ada di [kicad/proyek/hgd-v1.kicad_sch](kicad/proyek/hgd-v1.kicad_sch). Tabel dan batasan di bawah adalah usulan penempatan v2 yang lama; posisi final ada di gambar. Koordinat usulan v2: KiCad (mm, Y ke bawah), relatif terhadap U2 di (131,73; 109,475; rotasi 180; B.Cu). Diturunkan dari tata letak di Fusion (±1 mm). Arah: +Y menuju antena; +X menuju tepi PCB LCD di tutup.

| Ref | Sisi | Posisi | Catatan |
|---|---|---|---|
| J1 HX711 | B | pin 1 (158,5; 86,0), pin ke +Y | Modul 24 x 15,6 menggantung ke +X (di bawah area LCD), sudut terjauh dari antena |
| C2 10 µF | B | pusat (150,8; 88,7) | +3V3 |
| C1 100 nF | B | pusat (150,8; 94,4) | +3V3 |
| J2 LCD | B | pin 1 (159,0; 142,0), pin ke +Y | Di luar zona antena |
| C3 10 µF | B | pusat (164,0; 143,3) | +5V; di sisi LCD dari J2 (posisi di bawah J2 masuk zona antena) |
| C4 100 nF | B | pusat (165,0; 148,6) | +5V |
| J4 HV | B | pin 1 (114,0; 96,0), pin ke +Y | Sisi dalam, dekat pin 30 (5 V) |
| J3 LV | B | pin 1 (103,84; 96,0), pin ke +Y | Jarak J3-J4 10,16 mm, terukur pada modul (jangka sorong) |
| SW1 | A | pusat (158,5; 105,8); pad (156,25/160,75; 102,55/109,05) | Urutan sisi atas searah U2: SW1 → R1 → D1 |
| R1 | A | pad (158,5; 117,1) dan (158,5; 127,26), vertikal | Pad 1 ke GPIO27 |
| D1 | A | K (157,23; 134,5), A (159,77; 134,5) | - |

Batasan penempatan:
1. **Tepi PCB LCD (tutup):** komponen sisi atas harus di luar jejak PCB LCD agar menembus tutup. Courtyard SW1 sampai x 162,25 masih ±3,75 mm dari tepi LCD (±x 166 menurut Fusion).
2. **Zona antena:** x 107,95-155,64, y 128,46-149,95 (15 mm di samping dan depan antena; angka 15 mm dari ringkasan pedoman Espressif oleh NextPCB, belum dicocokkan ke dokumen Espressif). Jalur SDA/SCL, +5V, tombol, dan LED mengitari zona ini.
3. **Modul yang menggantung:** DevKit, HX711, dan shifter sama-sama ±8,5 mm di bawah PCB; badannya tidak boleh saling menimpa (badan shifter x ±102,2-115,6; tepi DevKit x 117,5).
4. **Kaki THT:** komponen sisi bawah disolder dari sisi atas, jadi sisi atas di atas J1-J4 dan C1-C4 tidak kosong. Kaki SW1/R1/D1 tidak boleh jatuh di badan soket.
5. **Lubang M3:** satu di dekat SW1 supaya PCB tidak melentur saat tombol ditekan.

**Aturan desain PCB:**
1. Bagian yang cepat aus berada di bagian murah: soket di PCB, modul dicolok.
2. Jalur sinyal pendek; kapasitor 100 nF paling dekat ke beban, 10 µF sebagai bulk.
3. Antena modul bebas tembaga dan jauh dari kabel sinyal HX711 dan level shifter.
4. Elektrolit berpolaritas (+ ke rail); keramik tidak.
5. Pin 1 dan sisi HV/LV ditandai di B.Silkscreen.
6. Tanpa proteksi polaritas, sekering, atau ESD; cukup untuk perangkat berdaya USB.

### 8.5 Setelan KiCad langkah demi langkah (papan akhir 26 Okt. 2026, revisi 12 Nov. 2026)

Setelan yang dipakai untuk `hgd-v1`, diambil dari berkas [kicad/proyek/hgd-v1.kicad_pcb](kicad/proyek/hgd-v1.kicad_pcb) dan [hgd-v1.kicad_pro](kicad/proyek/hgd-v1.kicad_pro) serta tangkapan dialog Plot dan Generate Drill Files 26 Okt. 2026 (tangkapan itu tidak di repo karena memuat jalur folder lokal). KiCad 10.0. Semua angka dalam mm kecuali disebut lain. Ulangi urutan ini untuk revisi berikutnya. ☑ = dicentang, ☐ = tidak.

#### 8.5.1 Board Setup (File > Board Setup)

1. **Board Stackup > Physical Stackup:** 2 lapis tembaga; tebal papan 1,6; inti FR4 1,51 (εr 4,5, loss tangent 0,02); tembaga F.Cu dan B.Cu 0,035 (35 µm); solder mask 0,01 per sisi; copper finish "None" (finishing dipilih saat memesan, bukan di KiCad).
2. **Design Rules > Constraints** (dari panduan aturan desain JLCPCB, jlcpcb.com/blog/pcb-design-rules-best-practices):

| Setelan | Nilai |
|---|---|
| Minimum clearance | 0 (jarak antartembaga diatur net class, langkah 3) |
| Minimum track width | 0,2 |
| Minimum annular width (via) | 0,1 |
| Minimum via diameter | 0,5 |
| Minimum through hole | 0,3 |
| Hole clearance | 0,25 |
| Hole to hole clearance | 0,25 |
| Copper to edge clearance | 0,5 |
| Minimum thermal relief spoke count | 2 |
| Minimum text height / thickness | 0,8 / 0,08 |

3. **Design Rules > Net Classes:** hanya kelas `Default`: clearance 0,2; track width 0,2; via diameter 0,6; via hole 0,3. Tidak ada kelas khusus daya; lebar jalur daya diketik saat routing (8.5.2).
4. **Design Rules > Pre-defined Sizes:** kosong (lebar jalur dan ukuran via diketik langsung).
5. **Solder Mask/Paste:** pad-to-mask clearance 0; via ditutup solder mask (tenting) di kedua sisi (bawaan).

#### 8.5.2 Routing (manual, tanpa autorouter)

1. Pakai belokan 45° sejak awal (pelajaran 26 Okt.: tiga sudut 90° di tengah jalur baru ketahuan di akhir dan harus diperbaiki). Sudut 90° hanya boleh tepat di pad; empat yang tersisa ada di pad.
2. Lebar jalur:

| Jalur | Net | Lebar |
|---|---|---|
| Sinyal | HX_DT, HX_SCK, SDA/SCL sisi 3V3 dan 5V, BTN, LED_DRV, LED_A, PWR_LED_A | 0,3 |
| Daya | +3V3, +5V | 0,5 |
| GND (jalur di luar pour) | GND | 0,5 |

3. Via: sinyal 0,8 / bor 0,3 (2 buah: SDA_5V dan LED_DRV); jahit GND 0,6 / bor 0,3 (56 buah, 8.5.4).
4. Aturan rute: SDA/SCL, +5V, tombol, dan LED memutari area antena (8.5.3); tidak ada jalur di bawah kepala baut H1-H4; jalur 5 V dari DevKit pendek ke level shifter, lalu ke J2 memutari antena. Hasil: 103 segmen di F.Cu, 83 di B.Cu.
5. Kemampuan arus (rumus IPC-2221, tembaga 35 µm, lapis luar): 0,5 mm ≈ 1,4 A, 0,3 mm ≈ 1,0 A. Arus terbesar di papan ≈ 27 mA (LCD, Bagian 5.1), jadi lebar dipilih supaya kuat dan mudah dibuat, bukan karena arus.

#### 8.5.3 Area antena (Place > Add Rule Area)

1. Gambar persegi di atas ujung antena DevKit, x 155,2 sampai 170,3, y 104,7 sampai 149,0 (koordinat papan).
2. Nama `ESP32 Antenae`; lapis F.Cu dan B.Cu.
3. Larangan: tracks, vias, copper pour (☑ tidak diizinkan); pads dan footprints diizinkan.

#### 8.5.4 Pour GND (Place > Add Filled Zone), satu zona per lapis

1. Gambar outline zona mengikuti tepi papan (Edge.Cuts) di F.Cu; ulangi di B.Cu.
2. Dialog Copper Zone Properties:

| Setelan | F.Cu | B.Cu |
|---|---|---|
| Net | GND | GND |
| Zone name | `GND_1` | `GND` |
| Zone priority | 1 | 0 |
| Clearance | 0,5 | 0,5 |
| Minimum width | 0,25 | 0,25 |
| Pad connections | Thermal reliefs | Thermal reliefs |
| Thermal relief gap | 0,5 | 0,5 |
| Thermal spoke width | 0,5 | 0,5 |
| Fill | Solid | Solid |
| Remove islands | Always | Always |
| Outline display | Hatched, 0,5 (hanya tampilan) | Hatched, 0,5 |

3. Edit > Fill All Zones (tombol `B`). Area antena (8.5.3) otomatis kosong di kedua lapis.
4. Via jahit: tambah via 0,6 / 0,3 dengan net GND sampai setiap potongan pour di kedua lapis kena minimal satu via; jauhkan dari tepi papan (beberapa via digeser setelah cek JLCDFM, 26 Okt.). Lalu Fill All Zones lagi.
5. Gunanya: arus balik GND punya jalan lebar dan pendek (noise dan jatuh tegangan kecil), jalur sinyal terlindungi, dan via menyatukan potongan pour menjadi satu GND.

#### 8.5.5 DRC (Inspect > Design Rules Checker)

1. ☑ Refill all zones before performing DRC; ☑ Test for parity between PCB and schematic.
2. Run DRC. Hasil 12 Nov.: 0 error, 0 warning, 0 unconnected, 0 schematic parity, 0 exclusions. Ignored tests: footprint berbeda dari salinan pustaka (Board Setup > Violation Severity, `lib_footprint_mismatch` = Ignore sejak 12 Nov.; footprint U2, C2, C3 sengaja disunting; 26 Okt. masih berupa 3 exclusions), ditambah 5 uji: footprint tanpa courtyard, ujung jalur tidak di tengah via, geometri profil tuning, filter footprint simbol, tipe komponen footprint.

#### 8.5.6 Plot Gerber (File > Fabrication Outputs > Gerbers)

1. Plot format **Gerber**; Design variant `<Default>`; Output directory `gerber/` (relatif ke folder proyek).
2. **Include Layers:** ☑ F.Cu, B.Cu, F.Silkscreen, B.Silkscreen, F.Mask, B.Mask, Edge.Cuts; lapis lain ☐. **Plot on All Layers:** semua ☐.
3. **General Options:** ☐ Plot drawing sheet; ☑ Subtract soldermask from silkscreen; ☑ Indicate DNP on fabrication layers, pilihan **Cross-out**; ☐ Sketch pads on fabrication layers; Drill marks **None**; Scaling **1:1**; ☐ Use drill/place file origin; ☐ Mirrored plot; ☐ Negative plot; ☑ Check zone fills before plotting.
4. **Gerber Options:** ☑ Use Protel filename extensions; ☑ Generate Gerber job file; Coordinate format **4.6, unit mm**; ☑ Use extended X2 format; ☑ Include netlist attributes; ☐ Disable aperture macros.
5. Klik **Plot**. Output Messages: 0 errors, 0 warnings; bar bawah menunjukkan jumlah pelanggaran dan pengecualian DRC (26 Okt.: "0 known DRC violations; 3 exclusions"; sejak 12 Nov. tidak ada pengecualian). Jangan arahkan Output directory ke folder arsip.

#### 8.5.7 Berkas bor (Generate Drill Files, dari dialog Plot)

1. Output folder sama dengan Gerber.
2. Format **Excellon**: ☐ Mirror Y axis; ☐ Minimal header; ☐ PTH and NPTH in single file (jadi `PTH.drl` dan `NPTH.drl` terpisah); ☐ Use alternate drill mode for oval holes.
3. ☑ Generate map: **PDF**.
4. Options: Origin **Absolute**; Units **Millimeters**; Zeros **Decimal format (recommended)**; Precision 3:3.
5. Klik **Generate**. Berkas posisi komponen (pick-and-place) tidak dibuat: semua komponen THT dan disolder sendiri.

#### 8.5.8 ZIP dan cek pabrik

1. Kompres ke-12 berkas (7 Gerber, job file, `PTH.drl`, `NPTH.drl`, 2 peta bor PDF) menjadi `Gerber_Kelompok-01_hgd-v1.zip`. Isi bor: 128 lubang berlapis (70 kaki komponen + 58 via) dan 4 lubang baut Ø3,0 tak berlapis.
2. Unggah ke JLCDFM (viewer dan DFM check JLCPCB). Hasil 26 Okt.: terbaca 2 lapis, 80 x 55 mm; 0 sudut tajam; jarak antarjalur minimum 0,2 mm (baik); cincin tembaga lubang 0,25 mm (baik); solder mask dan lubang bor tanpa masalah. Temuan silkscreen: 5 "bahaya" + 2 peringatan jarak tulisan ke pad (minimum 0,09 mm) dan 80 peringatan tebal garis tulisan (0,12 mm), berasal dari garis bawaan footprint pustaka KiCad, bukan tulisan tim; tidak memengaruhi fungsi listrik. Hasil 12 Nov. (setelah garis silkscreen footprint D1, D2, R1, R2 yang dekat pad dihapus): silkscreen ke pad **0 temuan** (minimum 0,19 mm); tebal garis 76 peringatan (0,12 mm, garis footprint pustaka); pemeriksaan lain sama.
3. Setiap perubahan papan sesudah ekspor berarti DRC dan ekspor ulang: Gerber adalah "foto" papan saat diekspor.

---

## 9. PEMERIKSAAN KOMPONEN

### 9.1 Pemeriksaan load cell (CZL 601 80 kg, 10 Okt. 2026)

| Pemeriksaan | Hasil | Arti |
|---|---|---|
| Dimensi | 130 x 28 x 21,5 mm | Cocok dengan Eagle Weigh (130 x 28 x 22); lebar 28 mm, bukan 30 mm; tinggi 0,5 mm kurang dari nilai gambar |
| Kabel | 4 kabel: merah, hitam, putih, hijau | Sama jumlahnya dengan datasheet; warnanya dipetakan ulang |
| Resistansi (multimeter DT9205A, rentang 2k, hasil tampil dalam kohm: 0,306 = 306 ohm) | Hitam-putih 393 ohm; merah-hijau 347 ohm; empat pasangan silang 260-306 ohm. Diulang dua kali, nilai sama | Pasangan masukan (eksitasi): datasheet 401 +-10 ohm, terukur 393, di dalam rentang. Pasangan keluaran (sinyal): datasheet 350 +-5 ohm, terukur 347, di dalam rentang. Pasangan silang memberi angka antara keduanya, sesuai jembatan penuh |
| Pemetaan warna | **Eksitasi = hitam dan putih; sinyal = merah dan hijau** | Bertentangan dengan datasheet (merah/hitam eksitasi, hijau/putih sinyal) dan listing penjual. Jangan menyambung berdasarkan warna datasheet |
| Uji bertegangan | ✔ 15 Okt. 2026 lewat HX711 | Modul merespons; E1 lolos (Bagian 4) |

Penyimpanan: kotak kedap udara dengan gelembung plastik (sisi gelembung menghadap sel), paket silika gel di luar bungkus gelembung, di laci bawah lemari; jauhkan dari kulkas (kondensasi dan getaran); jangan ada beban di atasnya dan jangan dibawa lewat kabel. Ujung kabel telanjang ditutup (isolasi PVC atau selongsong susut; selotip kertas hanya untuk label), dan tiap kabel diberi label peran dan hasil ukur. Biarkan kotak mencapai suhu ruang 10-15 menit sebelum dibuka.

### 9.2 Uji bench modul (15 Okt. 2026)

| Uji | Hasil |
|---|---|
| U4 pemindai I2C | ✔ 0x27 |
| U5 tegangan SDA/SCL backpack (di VIN) | 4,93 V → level shifter wajib (Bagian 6) |
| U7 HX711 | ✔ DT turun, modul merespons |
| U8 tombol dan LED | Sebagian: 3 TAP dan 1 TAHAN terklasifikasi benar; uji penuh 10/10 tidak dijalankan (batasan) |
| E1 noise 60 s | ✔ σ 38,2 counts (0,0007 kg); `THRESHOLD_ONSET_KG` = 1,0 kg |

### 9.3 Kode uji

- [esp32_uji_awal.ino](../firmware/sketches/esp32_uji_awal/esp32_uji_awal.ino): uji loopback pin proyek (DS-ESP1).
- [uji_lcd_i2c](../firmware/sketches/uji_lcd_i2c/uji_lcd_i2c.ino), [uji_hx711](../firmware/sketches/uji_hx711/uji_hx711.ino), [uji_tombol_led](../firmware/sketches/uji_tombol_led/uji_tombol_led.ino): uji per modul (U4, U7, U8).
- [uji_bench_hgd](../firmware/sketches/uji_bench_hgd/uji_bench_hgd.ino): satu sketsa breadboard untuk U4, U7, U8, dan E1 sekaligus; dipakai pada uji 15 Okt. 2026.

---

## 10. Status akhir

1. ✔ Jarak baris header level shifter terukur 10,16 mm; J3-J4 memakai jarak ini.
2. ✔ Header HX711 dan urutan pin J1: modul terpasang di J1 dan bekerja di papan nomor 1 (2 Des. 2026).
3. ✔ Berkas KiCad dibersihkan (Bagian 8.3).
4. ✔ Edge.Cuts 80 x 55 mm; lubang H1-H4 di sudut, pola sama dengan LCD dan DevKit (keputusan 17 Okt. 2026; tidak ada M3 dekat SW1).
5. ✔ Jalur dan DRC: dua lapis, sinyal 0,3 mm, rail 0,5 mm; pour GND kedua lapis dan via jahit GND (56 pada papan akhir 26 Okt. 2026); jalur mengitari zona antena.
6. ✔ Penanda HV/LV dan label soket di B.Silkscreen; nomor tim dan nama proyek di F.Silkscreen.
7. U6 (E+, E− modul HX711) ✔ 24 Okt. 2026. U8 penuh (10 tap, 10 tahan) tidak dijalankan (batasan); tombol bekerja di semua sesi lab dan demo UAS.
8. ✔ PCB disetujui; Gerber Revision 2 dikumpulkan 12 Nov. 2026 dan diteruskan ke pabrik. Gerber diekspor ulang dan dicek di JLCDFM 26 Okt. 2026, lalu lagi 12 Nov. 2026 (silkscreen dirapikan, D2 digeser). Papan tiba 25 Nov. 2026; cek multimeter papan 1-3 lolos 30 Nov. 2026; papan nomor 1 disolder 2 Des. 2026.
9. ✔ PDF skema 26 Okt. 2026 ([kicad/pdf/skema-hgd-v1.pdf](kicad/pdf/skema-hgd-v1.pdf)). BOM ada di Bagian 7.1 [catatan proyek](../catatan-proyek-hgd.md).
10. ✔ Gambar [gambar/penempatan-pcb-hgd.svg](gambar/penempatan-pcb-hgd.svg) diperbarui ke papan akhir 26 Okt. 2026 (27 Okt. 2026), disesuaikan dengan papan 12 Nov. 2026.
11. ✔ Bahan laporan: tangkapan ERC, DRC, Assign Footprints, dan render papan/3D 26 Okt. 2026 (`gambar/`); lebar jalur dan kemampuan arus (Bagian 8.5.2).
12. Revisi v2 tidak dibuat; papan v1 dipakai sampai akhir. Bila suatu saat dibuat: label nama jalur (net label) di skema (HX_DT, HX_SCK, SDA_3V3, SCL_3V3, SDA_5V, SCL_5V, BTN, LED) dan simbol daya +3V3/+5V/GND; garis silkscreen 0,12 mm (76 peringatan JLCDFM, Bagian 8.5.8) dipertebal; tombol SW1 yang lebih tinggi agar menembus lid.
13. ✔ `hgd-v1.step` diganti versi papan 12 Nov. 2026 (16 Nov. 2026; D2 di x 136,02). Render papan/3D di `gambar/` tetap dari 26 Okt. (D2 di posisi lama, selisih 0,52 mm). Lubang LED D2 di lid housing elektronik dipindah ke x −15,0 (16 Nov. 2026) ([desain-housing-elektronik.md](../housing-elektronik/desain-housing-elektronik.md)).

---

## 11. Perubahan

| Versi | Tanggal | Perubahan |
|---|---|---|
| v12 | 18 Des. 2026 | Baris "Belum" di bukti Bagian 8 diganti hasil fisik; polaritas kabel yang terpasang ditulis di Bagian 4 |
| v11 | 16 Des. 2026 | Status akhir: papan tiba 25 Nov. 2026, papan nomor 1 disolder 2 Des. 2026 dan dipakai sampai demo UAS; LED, tombol, housing grip di Bagian 1; Bagian 10 "Sisa pekerjaan" menjadi "Status akhir" |
| v10 | 16 Nov. 2026 | Status: PCB disetujui, Gerber Revision 2 diteruskan ke pabrik (Bagian 1, 8, 10 butir 8); `hgd-v1.step` diganti versi 12 Nov. 2026; lubang D2 di lid sudah dipindah (butir 13); ZIP Gerber Revision 2 masuk repo (`kicad/gerber/`) |
| v9 | 12 Nov. 2026 | Revisi papan 12 Nov. 2026: garis silkscreen footprint D1, D2, R1, R2 yang dekat pad dihapus; D2 digeser 0,52 mm (segaris SW1) dengan dua segmen jalur GND; tiga via jahit di tepi bawah digeser; uji `lib_footprint_mismatch` dan `lib_symbol_mismatch` diatur ignore (pengecualian dihapus); ERC dan DRC ulang; Gerber diekspor ulang dan dicek di JLCDFM (silkscreen ke pad 0 temuan); gambar penempatan disesuaikan; render dan STEP belum dibuat ulang |
| v8 | 27 Okt. 2026 | Versi akhir papan 26 Okt. 2026: judul "Digital Hand Grip Dynamometer", silkscreen tiga baris di kedua sisi (18 Okt.), tiga belokan 45° dan via dijauhkan dari tepi (posisi footprint tetap; 56 via GND), stackup; ERC dan DRC ulang (DRC 3 pengecualian, spoke thermal U2 tidak lagi); Gerber diekspor ulang dan dicek di JLCDFM; Bagian 8.1a daftar Assign Footprints; Bagian 8.5 setelan KiCad langkah demi langkah (Board Setup, routing, area antena, pour GND, DRC, Plot, bor, ZIP); hasil JLCDFM; kemampuan arus jalur (IPC-2221); daftar silkscreen; revisi v2 di Bagian 10; PDF skema, `.kicad_pro`, tangkapan dan render di repo; gambar penempatan diganti versi papan akhir 26 Okt. (dicek terhadap berkas papan); STEP diganti versi 26 Okt. (tanpa soket DevKit) dan salinan verbatim dihapus |
| v7 | 25 Okt. 2026 | Arus D1 terukur (4,9 mA) di tabel komponen; U6 selesai; tautan ke rangkuman pembacaan multimeter |
| v6 | 24 Okt. 2026 | Breadboard: C3 dan C4 dipindah dari +3V3 ke +5V sesuai skema (Bagian 5.1, Bagian 6, tabel Bagian 8), dengan hasil cek; gambar wiring di protokol arus rail |
| v5 | 24 Okt. 2026 | Bagian 5.1: arus tiap rail terukur (uji S3), diam dan puncak, dengan estimasi papan DevKit dan perbandingan terhadap S3 |
| v4 | 17 Okt. 2026 | **Skema dan PCB v1 selesai (belum disetujui)**; gambar penempatan diperbarui dari papan final (D2/R2, pour GND, via); Gerber diekspor ulang dan dicek di viewer JLCPCB; berkas KiCad, salinan 3D, dan STEP di repo; log kerja KiCad; pembersihan berkas dan sisa pekerjaan diperbarui; pour GND F.Cu dan B.Cu + 57 via jahit; nomor tim dan nama proyek di silkscreen; lubang mounting dipertahankan; KiCad diizinkan sebagai pengganti EasyEDA; LED daya D2 (3 mm) + R2 220 ohm dari +3V3; netlist dan keputusan desain diperbarui; ERC 0 error (no-connect, `PWR_FLAG`); hitungan pull-up I2C terukur (LV 9,86 kΩ, HV 3,17 kΩ gabungan): tanpa pull-up tambahan; tegangan shifter tersolder 3,26 V / 4,98 V |
| v3 | 16-17 Okt. 2026 | 17 Okt.: teks gambar dari silkscreen berkas papan; Gerber diekspor dan dicek (belum di repo). 16 Okt.: gambar `penempatan-pcb-hgd.svg` diganti dengan PCB v1 berjalur final dari berkas KiCad (lolos DRC, belum disetujui); skema `hgd-v1.kicad_sch` ditambahkan di `kicad/proyek/` |
| v2 | 16 Okt. 2026 | R1 100 → 220 ohm; catu LCD diputuskan (5 V + level shifter BSS138 4 kanal); rail +5V; tanpa baterai; DevKit dan semua soket di sisi bawah, modul dicolok ke soket (HX711 langsung); netlist KiCad `hgd-v1`; usulan penempatan v2 dan gambar; hasil uji bench 15 Okt. 2026 |
| v1 | 10-14 Okt. 2026 | Draf PCB v1 take-home: soket DevKit J1/J2, header jantan J3/J4 dengan kabel jumper, rail 3,3 V saja |

---

*Catatan kerja proyek akhir mata kuliah embedded system. Bukan dokumen yang dinilai.*
