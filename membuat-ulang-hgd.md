# Membuat Ulang HGD dari Nol (v1)

Urutan lengkap untuk membuat satu alat yang sama, hanya dengan isi repo ini: salin repo, beli komponen, PCB, cetak 3D, solder, nyala pertama, firmware, rakit, kalibrasi ulang, satu sesi uji. Disusun 18 Des. 2026 dari alat yang dipakai di demo UAS (firmware 1.4.1, PCB `hgd-v1` Revision 2). Rincian tiap langkah ada di dokumen yang ditautkan; bagian ini hanya urutan, angka penting, dan peringatannya.

> **Yang bisa merusak komponen. Baca sebelum menyolder.**
> 1. **Level shifter terbalik** memberi 5 V ke GPIO21/22. Batas mutlak pin ESP32 sekitar 3,6 V. Sisi LV ke J3, sisi HV ke J4.
> 2. **DevKit terbalik atau bergeser satu lubang** memasukkan 5 V ke jalur 3,3 V. Pin 3V3 DevKit harus di pad persegi (pad 1) U2.
> 3. **Kapasitor elektrolit (C2, C3) terbalik** bisa panas atau meletus. Kaki panjang = +, ke lubang bertanda `+`.
> 4. **Catu luar ke VIN bersamaan dengan USB**: jangan pernah. Alat ini hanya dicatu USB.
> 5. Solder, colok, dan cabut modul atau kabel hanya saat USB **tercabut**.
> 6. **Gaya tekan paling tinggi 40 kg.** Batas ini dari Spacer A (PLA), bukan dari load cell (Bagian 4).

## 1. Menyalin repo

- **Fork** di GitHub, atau `git clone https://github.com/raden-ayu44/embedded-systems-finpro.git`. Riwayat Git ikut tersalin, jadi versi lama (misalnya firmware tahap UTS, 27 Okt. 2026) tetap bisa dibuka dengan `git log` dan `git checkout <commit>`.
- Pertahankan kredit pembuat library, simbol dan footprint, buku, dan datasheet. Hak atas PDF di folder `pdf/` tetap pada penerbitnya.
- Jangan memasukkan CSV pengukuran atau nama orang ke repo publik.

Untuk **mempelajari** alatnya, mulai dari urutan baca di [README](README.md#mulai-di-sini-firmware-dan-purwarupa).

## 2. Komponen

Daftar lengkap dengan spesifikasi, jumlah, dan harga Okt. 2026 ada di Bagian 7.1 [catatan proyek](catatan-proyek-hgd.md#71-bom). Yang harus cocok dengan PCB dan housing:

| Komponen | Yang harus sama |
|---|---|
| ESP32 DevKit V1 | versi **30 pin**, jarak antarbaris 25,4 mm, pin 3V3 dan VIN di ujung yang sama (dekat USB). Versi 36 atau 38 pin tidak masuk |
| Modul HX711 | papan XFW-HX711, header berurutan GND, DT, SCK, VCC |
| Level shifter | BSS138 4 kanal, urutan LV1, LV2, LV, GND, LV3, LV4 (sisi HV sama), jarak antarbaris 10,16 mm |
| LCD 1602 + backpack | backpack PCF8574T, alamat **0x27**. PCF8574AT memakai alamat lain (biasanya 0x3F): ubah `LCD_ADDR` di `config.h` |
| Load cell | CZL 601 80 kg, 130 x 28 x 21,5 mm, lubang M6. Unit lain **wajib dikalibrasi ulang** (Bagian 8) |
| Tombol SW1 | 6 x 6 mm, 4 kaki. Desain memakai tinggi 13 mm supaya menembus lid (belum pernah dicoba); yang terpasang versi pendek, ditekan lewat lubang lid dengan ujung pulpen |
| Baut grip | flange bolt M6 x 25, 4 buah, **tanpa ring**. Lebih panjang atau memakai ring: ujung atau kepala baut mentok |

Di luar BOM: klem C (dalam leher > 30 mm), dan alat kalibrasi (dumbbell, timbangan dapur, sling, karabiner, tas; daftarnya di [protokol kalibrasi](kalibrasi/protokol-kalibrasi-hgd.md#alat-dan-bahan)).

## 3. PCB

1. Unggah [`Gerber_Kelompok-01_hgd-v1.zip`](pcb/kicad/gerber/Gerber_Kelompok-01_hgd-v1.zip) ke pabrik PCB: **2 lapis, 80 x 55 mm, tebal 1,6 mm**, pilihan lain bawaan pabrik.
2. Untuk mengubah desain, buka proyek di [`pcb/kicad/proyek/`](pcb/kicad/proyek/) dengan KiCad 10. Langkah ekspor Gerber ada di Bagian 8.5 [desain PCB](pcb/desain-pcb-hgd.md).
3. Saat papan tiba, **sebelum menyolder**, cek dengan multimeter mode bunyi. Kelima pasangan ini harus **tidak berbunyi**:

| Probe A | Probe B | Bila berbunyi |
|---|---|---|
| U2 pad 1 (3V3, persegi) | U2 pad 2 (GND) | 3V3 hubung singkat |
| U2 pad 30 (VIN) | U2 pad 29 (GND) | 5 V USB hubung singkat |
| U2 pad 1 (3V3) | U2 pad 30 (VIN) | 5 V masuk ke jalur 3,3 V |
| J3 pin 1 | J4 pin 1 | 5 V masuk ke GPIO21 |
| J3 pin 2 | J4 pin 2 | 5 V masuk ke GPIO22 |

Pad U2 bernomor 1-15 di satu baris dan 16-30 di baris seberang; pad 30 tepat di seberang pad 1. Daftar jalur yang harus **tersambung** ada di sheet Netlist [pcb_netlist.xlsx](pcb/pcb_netlist.xlsx).

## 4. Cetak 3D

Berkas siap cetak (satuan mm, skala 100 %): [`housing-elektronik/stl/`](housing-elektronik/stl/) dan [`housing-load-cell/stl/`](housing-load-cell/stl/). Pengaturan yang dipakai 24 Nov. 2026 (Bambu Lab X1 Carbon, nozzle 0,4, Textured PEI, PLA, preset 0,20 mm Standard, kira-kira 3 jam dan 125 g):

| Berkas | Dinding | Infill | Support | Arah |
|---|---|---|---|---|
| `Body.stl` | 3 | 15 % | tidak | lantai di bed |
| `Lid.stl` | 3 | 15 % | tidak | **diputar 180°** (muka luar di bed). Diputar, bukan dicerminkan: cermin memindahkan lubang ke sisi yang salah |
| `Spacer_A.stl`, `Spacer_B.stl` | **5** | **80 %** | tree (auto) | lihat [petunjuk Fusion](housing-load-cell/fusion/work_instructions_fusion_housing_grip.md#aturan-cetak-yang-dipakai) |
| `Clamp_Pad.stl` | **5** | **80 %** | tidak | **dibalik**: muka datar di bed, bibir ke atas |

- **Jangan kurangi dinding dan infill Spacer.** Batas 40 kg dihitung dari luas padat Spacer A; dengan cetakan ini faktor keamanannya tepat sekitar 3 pada 40 kg, dan kuat tekan PLA 40 MPa yang dipakai adalah angka umum yang tidak diuji.
- Lubang di model sengaja lebih besar ±1 mm karena menyusut saat dicetak. Printer lain bisa berbeda: ukur satu lubang dulu (M6 di Spacer harus lolos baut).
- Support menutup terowongan zip tie di Spacer A pada cetakan kami. Matikan support di terowongan itu (support blocker) bila ingin memakai zip tie; cara ini belum dicoba.
- Mengubah ukuran: model STEP, parameter CSV, dan petunjuk ada di folder `fusion/` masing-masing. Berkas asli Fusion tidak ada di repo; STEP bisa dibuka di CAD apa pun, tetapi tanpa riwayat parametriknya.

## 5. Solder

Semua soket dan kapasitor masuk dari **sisi bawah** (tulisan HX711, LV 3V3, HV 5V); resistor, LED, dan tombol dari **sisi atas**. Render: [atas](pcb/gambar/pcb-atas-hgd-v1.png), [bawah](pcb/gambar/pcb-bawah-hgd-v1.png).

| Urutan | Komponen | Catatan |
|---|---|---|
| 1 | R1, R2 (220 Ω) | tidak berkutub |
| 2 | Soket U2 (dua 1x15) | pakai DevKit sebagai cetakan; solder keempat ujung dulu, cek tegak, lalu sisanya. Beri titik spidol di ujung pad 1 |
| 3 | Soket J3, J4, J1, J2 | level shifter dan HX711 sebagai cetakan |
| 4 | C1, C4 (100 nF), lalu C2, C3 (10 µF) | C2 dan C3 **berkutub** |
| 5 | D2 (3 mm), D1 (5 mm) | kaki pendek (katode) ke pad persegi; cocokkan tinggi dengan lid |
| 6 | SW1 | |

Potong sisa kaki sampai 1-2 mm. Lalu **ulangi lima cek di Bagian 3**. Pada dua baris pertama, bunyi sebentar lalu diam itu normal (kapasitor terisi). Bila ada yang berbunyi terus, jangan sambungkan DevKit dan USB.

**Load cell ke modul HX711** (disolder di pad modul): hitam ke E+, putih ke E−, hijau ke A+, merah ke A−. Ini hasil ukur unit kami dan **berbeda dari warna di datasheet**. Pada unit lain ukur dulu resistansi antarkabel: pasangan terbesar (±400 Ω) = eksitasi (E+/E−), pasangan ±350 Ω = sinyal (A+/A−).

## 6. Nyala pertama

1. Colokkan **DevKit saja**: 3V3 di pad 1, kedua baris penuh 15 pin, USB keluar dari tepi papan. Dengan USB masih tercabut, cek bunyi: 3V3 DevKit ke J1 pin 4, dan VIN DevKit ke J2 pin 2. Keduanya harus berbunyi; bila tidak, DevKit terbalik atau bergeser.
2. Sambungkan USB. D2 harus menyala. Bau, panas, atau asap: cabut segera.
3. Ukur tegangan terhadap GND:

| Titik | Harus | Terukur di papan nomor 1 |
|---|---|---|
| J1 pin 4 (3V3) | 3,2-3,4 V | 3,29 V |
| J3 pin 3 (LV) | 3,2-3,4 V, **bukan 5 V** | 3,29 V |
| J2 pin 2 (5V) | 4,8-5,1 V | 5,0 V |
| J4 pin 3 (HV) | 4,8-5,1 V | 5,0 V |

4. Cabut USB. Pasang level shifter (LV ke J3, HV ke J4), HX711 (GND ke pad persegi J1), dan LCD ke J2 dengan empat kabel F-M 10 cm: pin 1 GND, 2 VCC, 3 SDA, 4 SCL. Baca tulisan di backpack, jangan mengandalkan warna kabel.

## 7. Firmware dan logger

1. Ikuti [panduan menjalankan](laptop/panduan-menjalankan-hgd.md) Bagian 1-4: Arduino IDE, core esp32 **3.3.11**, LiquidCrystal_I2C **1.1.4**, lalu unggah `firmware/hgd/hgd/hgd.ino`. Versi dipatok karena hanya kombinasi ini yang diuji di alat; jangan diperbarui tanpa menguji ulang.
2. Cadangan bila Arduino IDE bermasalah: proyek PlatformIO di `firmware/hgd/` (versi platform dan library sudah dipatok). Klon bersih repo ini dikompilasi tanpa galat 18 Des. 2026.
3. Baris boot di Serial Monitor (115200) harus memuat `v1.4.1`. LCD menyala tanpa tulisan: putar trimpot kontras di backpack.
4. Nomor sesi di papan baru mulai dari awal, karena disimpan di flash ESP32 masing-masing.

Dengan load cell lain, firmware bisa terus menampilkan `Nol ulang: lepas` lalu galat `READING_INVALID`. Itu penjaga nol yang belum disetel untuk unit tersebut, dan selesai setelah Bagian 8.

## 8. Rakit dan kalibrasi ulang

1. Pasang Spacer A (ujung tetap, sisi kabel) dan Spacer B (ujung bebas) dengan dua baut masing-masing: **tanpa ring, panah stiker menghadap ke bawah**, rapat lalu tambah seperempat putaran. Jepit ujung tetap ke meja dengan klem C lewat Clamp_Pad. Gambar dan langkahnya ada di [protokol kalibrasi](kalibrasi/protokol-kalibrasi-hgd.md#langkah-terpandu-1-merakit-dan-menjepit).
2. Di dalam housing elektronik, **ikat selubung kabel load cell dengan cable tie** supaya inti kabelnya tidak tertarik atau tergesek. Tanpa ini alat kami kadang mengalami galat HX711 (ditemukan dan diperbaiki 15 Des. 2026).
3. Unggah [`uji_hx711`](firmware/sketches/uji_hx711/uji_hx711.ino), panaskan 10 menit, ketik `k` tanpa tas dan sling: angka itu menjadi `OFFSET_EXPECTED` (dibulatkan).
4. Jalankan protokol kalibrasi 0-6 kg, masukkan rata-ratanya ke blok Kalibrasi di [hgd_perhitungan.xlsx](kalibrasi/hgd_perhitungan.xlsx), dan ambil faktor skalanya **beserta tandanya** (count/g x 1000).
5. Di [`config.h`](firmware/hgd/hgd/config.h) ubah `SCALE_COUNTS_PER_KG` dan `OFFSET_EXPECTED`, unggah lagi firmware utama, lalu timbang satu beban yang tidak dipakai di regresi.

Nilai unit kami untuk perbandingan: −42.192 counts/kg, nol −43.700, R² 0,99999, galat titik terbesar 10 g terhadap garis (21 g di alat). Jangan memakai angka ini untuk load cell lain.

## 9. Uji akhir

Jalankan satu sesi lengkap dengan `logger.py` (Bagian 6-8 [panduan](laptop/panduan-menjalankan-hgd.md)). Alat dianggap benar bila:

- tiga percobaan dan ringkasan tersimpan, LCD menampilkan `Tersimpan S..`;
- baris terakhir logger `rekaman hilang: 0 upaya, 0 baris G`;
- uji galat di Bagian 11.2 [alur program](firmware/alur-program-hgd.md) berperilaku seperti tabelnya, minimal simulasi `s` (saturasi) dan `x` (di luar rentang).

## 10. Batasan yang ikut tersalin

- Yang terukur gaya tekan telapak sambil berdiri, bukan kekuatan genggam duduk seperti rencana awal.
- Kalibrasi hanya 0-6 kg; di atasnya perpanjangan garis, dicek dengan timbangan badan sampai ±17 kg (selisih sampai 3,5 %).
- Faktor skala 21 % di bawah nilai nominal datasheet; penyebabnya tidak diketahui.
- Kuat tekan PLA tidak diuji, dan tidak ada penahan beban lebih mekanis: firmware hanya memberi tanda di atas 40 kg.
- Arus total dari USB tidak diukur langsung (sebagian taksiran, Bagian 5.1 [desain PCB](pcb/desain-pcb-hgd.md)).

Usulan perbaikan bila papan dirancang ulang ada di Bagian 10 [desain PCB](pcb/desain-pcb-hgd.md) butir 12.

## 11. Yang tidak ada di repo

Berkas asli Fusion (`.f3d`), proyek slicer, CSV dan log sesi, laporan, serta berkas mata kuliah. Semua itu tidak dibutuhkan untuk membuat atau menjalankan alat, tetapi simpan sendiri bila ingin dipakai lagi.
