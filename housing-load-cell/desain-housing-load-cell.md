# Desain Housing Load Cell (v21)
**Proyek akhir - embedded system**

> Housing grip versi akhir: susunan **tekan telapak** tanpa pelat. Ujung tetap load cell dijepit ke tepi meja dengan klem C, telapak menekan ujung bebas lewat Spacer B. Housing elektronik (PCB, ESP32, LCD, HX711, tombol, LED) ada di [desain-housing-elektronik.md](../housing-elektronik/desain-housing-elektronik.md). Alasan ukuran, hitungan gaya, dan batas 40 kg ada di [protokol kalibrasi](../kalibrasi/protokol-kalibrasi-hgd.md).

Tautan balik: [catatan proyek](../catatan-proyek-hgd.md) · model: [fusion/load_cell_housing.step](fusion/load_cell_housing.step) · parameter: [fusion/fusion_parameters_housing_grip.csv](fusion/fusion_parameters_housing_grip.csv) · cara memodelkan: [fusion/work_instructions_fusion_housing_grip.md](fusion/work_instructions_fusion_housing_grip.md) (v13)

**Status akhir (16 Des. 2026): selesai dan dibekukan.** Dicetak 24 Nov. 2026, dirakit, dipakai untuk kalibrasi 4 Des. 2026, sesi lab 4, 8, dan 15 Des. 2026, dan demo UAS 16 Des. 2026.

## Daftar isi

- [HL1. Dua housing terpisah](#hl1-dua-housing-terpisah)
- [HL2. Pembanding alat komersial (dokumen pabrikan, bukan peer-review)](#hl2-pembanding-alat-komersial-dokumen-pabrikan-bukan-peer-review)
- [HL3. Susunan tekan telapak (versi akhir)](#hl3-susunan-tekan-telapak-versi-akhir)
- [HL4. Riwayat: desain pelat (Okt.-Nov. 2026, tidak dipakai)](#hl4-riwayat-desain-pelat-okt-nov-2026-tidak-dipakai)
- [HL5. Sumber rujukan housing (bukan peer-review)](#hl5-sumber-rujukan-housing-bukan-peer-review)
- [HL6. Riwayat versi](#hl6-riwayat-versi)

## HL1. Dua housing terpisah

- **Housing grip**: hanya load cell dengan tiga bagian cetak (Spacer A, Spacer B, Clamp_Pad). Tidak ada elektronik di bagian yang ditekan.
- **Housing elektronik**: PCB `hgd-v1` dengan ESP32, HX711, level shifter, tombol, LED, dan LCD di lid; kabel load cell masuk lewat slot.
- Alasan: elektronik tidak perlu berada di tangan, terlindung dari keringat dan benturan, dan dua bagian kecil lebih mudah dicetak terpisah.
- Konsekuensi: tombol START/NEXT ditekan dengan tangan lain atau oleh rekan; LCD dan LED diletakkan di meja dalam jangkauan kabel load cell.
- Pola serupa ada di alat komersial: Biopac dan Vernier memakai grip tanpa elektronik yang tersambung kabel ke unit terpisah (HL5).

## HL2. Pembanding alat komersial (dokumen pabrikan, bukan peer-review)

| Kode | Perangkat | Bentuk dan mekanisme | Rentang | Ukuran dan berat |
|---|---|---|---|---|
| KG1 | Kinvent K-Grip | Silinder, satu tangan, nirkabel | Maks 90 kgF | Tinggi 141 mm, 47 x 61 mm, 170 g |
| GA1 | GripAble | Rangka "C" lebar dan bulat untuk posisi konsisten | Teruji berulang sampai 90 kg | Lingkar 141 mm, 240 g plastik |
| VN1 | Vernier HD-BTA | Strain gauge isometrik, bodi memanjang dengan bantalan di kiri-kanan | 0-600 N (sekitar 61 kgf), aman sampai 850-900 N | Berkabel, tanpa layar |
| BP1 | Biopac SS25LA | Transduser isometrik, batang dengan posisi tangan ditentukan | 0-90 kg, rated 100 kg | Berkabel ke amplifier |
| PP1 | Push-pull aluminium (listing penjual) | Strain gauge, dua tangan | 0-100 kgF | 114 x 217 x 38 mm, 1,1 kg |

Pengamatan: alat kita (load cell 130 mm dijepit di meja) termasuk keluarga transduser lab yang berkabel (Biopac, Vernier), bukan alat saku. Prinsip isometrik (sensor nyaris tidak bergerak) dipenuhi karena load cell sendiri yang menahan beban, tanpa bagian lentur lain di jalur gaya.

## HL3. Susunan tekan telapak (versi akhir)

| Bagian | Ukuran dan bahan | Letak dan fungsi |
|---|---|---|
| Load cell CZL 601 80 kg | 130 x 28 x 21,5 mm (terukur) | Panah stiker di ujung bebas menghadap ke bawah, searah beban |
| Spacer A | Tebal 14 mm, PLA, 5 dinding, infill 80 % | Di bawah ujung tetap; satu-satunya bagian yang menyentuh meja; dinding dengan klem kabel bertakik |
| Spacer B | Tebal 14 mm, PLA, 5 dinding, infill 80 % | Di atas ujung bebas; tempat telapak menekan; dua ridge penahan sling kalibrasi |
| Clamp_Pad | 27 x 34 x 3 mm dengan bibir 2 mm, PLA, 5 dinding, infill 80 % | Di bawah sekrup klem C, supaya rahang baja menekan PLA, bukan load cell |
| Baut | Flange bolt M6 x 25 A2-70, tanpa ring, 2 per spacer | Ulir masuk 18 mm ke load cell, sisa 3,5 mm |

- **Jalur gaya:** telapak → Spacer B → load cell → Spacer A → tepi meja; klem C menekan Clamp_Pad, load cell, dan Spacer A ke meja.
- **Tanda faktor skala negatif:** pada susunan ini tekanan dari atas di ujung bebas terbaca negatif, jadi `SCALE_COUNTS_PER_KG` bertanda minus (−42 192 counts/kg setelah kalibrasi 4 Des. 2026).
- **Batas 40 kg:** ditentukan kekuatan Spacer A, bukan kapasitas load cell. Hitungannya di [protokol kalibrasi](../kalibrasi/protokol-kalibrasi-hgd.md) pers. 5-9 (kuat tekan PLA 40 MPa sebagai angka umum, belum diuji; faktor keamanan 3; dengan infill 80 % batas hitungannya ≈ 40,5 kg, jadi tidak ada sisa).
- **Cetak:** berkas yang dicetak ada di [stl/](stl/) (`Spacer_A.stl`, `Spacer_B.stl`, `Clamp_Pad.stl`); pengaturannya di [membuat-ulang-hgd.md](../membuat-ulang-hgd.md) Bagian 4.
- **Klem kabel:** lubang zip tie di klem kabel Spacer A tertutup support cetak yang tidak bisa dipotong, jadi zip tie tidak dipakai (2 Des. 2026); kabel hanya duduk di takik.
- **Pemakaian:** pengguna berdiri dan menekan Spacer B dengan telapak; di atas 10 kg telapak dialasi kain karena tepi Spacer B menekan telapak. Bekas cincin klem hanya ada di Clamp_Pad, tanpa penyok.
- **Batasan:** yang terukur adalah gaya tekan telapak, bukan kekuatan genggam seperti di proposal. Kuat tekan PLA cetak dan tinggi penutup strain gauge tidak diukur.

## HL4. Riwayat: desain pelat (Okt.-Nov. 2026, tidak dipakai)

Sampai 18 Nov. 2026 desainnya adalah grip dua batang: load cell di antara pelat A (telapak, tetap) dan pelat B (jari, bergerak), pelat aluminium polos 6061-T6 140 x 40 x 8 mm dengan spacer PLA 3 mm dan celah 3,0 mm. Pelat PLA 7 mm terbukti terlalu lentur, lalu pelat aluminium dihitung sebagai kantilever (lenturan ujung ≈ 0,56 mm, faktor aman penampang berlubang ≈ 2,4 pada 70 kgf, cara desain BJ4). Desain itu disetujui 17 Nov. 2026, tetapi tim memutuskan memakai tekan telapak (progress report 18 Nov. 2026), jadi pelat tidak dibeli dan tidak dicetak.

Hitungan lengkap, gambar SVG, skrip `generate_drawings.py`, dan berkas asumsi `asumsi.md` dihapus dari repo pada 16 Des. 2026 karena tidak berlaku lagi. Semuanya masih ada di riwayat Git (dokumen ini sampai v19).

## HL5. Sumber rujukan housing (bukan peer-review)

### HL5.1 Dokumentasi alat komersial (dokumen pabrikan dan penjual, BUKAN peer-review)

*Dipakai hanya sebagai pembanding bentuk dan rentang untuk desain housing (HL2). Halaman produk Biopac diblokir bot detection dan halaman produk Vernier terkena rate limit saat dibuka; data keduanya diambil dari datasheet dan manual yang tampil di hasil pencarian.*

| Kode | Isi (parafrase) | Sumber |
|---|---|---|
| KG1 | Kinvent K-Grip: bentuk silinder; tinggi 141 mm, lebar 47 mm, kedalaman 61 mm, 170 g; gaya maksimum 90 kgF; akuisisi 2000 Hz; nirkabel Bluetooth; baterai 12 jam | kinvent.com/kinvent-product/hand-dynamometer-k-grip/ dan jlwforce.com/products/kinvent-grip-dynamometer |
| GA1 | GripAble (Able Care): bentuk "C" yang lebih lebar dan bulat untuk menjaga posisi genggaman konsisten; lingkar 141 mm (Jamar 128 mm pada posisi 2); plastik 240 g (Jamar logam 490 g); diklaim tahan genggam berulang sampai 90 kg dan benturan jatuh; rata-rata membaca sekitar 69% dari Jamar PLUS+ untuk orang yang sama karena beda ukuran, bentuk, dan berat | able-care.co/blog/hand-dynamometer-guide |
| VN1 | Vernier HD-BTA: sensor gaya isometrik berbasis strain gauge; rentang 0-600 N (sekitar 61 kgf); resolusi 0,2159 N (halaman lain 0,2141 N); batas aman 850 N (halaman lain 900 N); akurasi ±0,6 N; daya 7 mA pada 5 VDC; kalibrasi pabrik berupa rumus linear slope dan intercept (contoh untuk kg: 18,0320 dan -1,9890); bisa untuk genggam atau jepit | vernier.com/hd-bta dan vernier.com/til/1431 |
| BP1 | Biopac SS25LA: transduser genggam isometrik; rentang isometrik 0-90 kg (kit BSL menyebut 0-50 kgf), rated 100 kg, sensitivitas 0,75 kg; posisi tangan didefinisikan (telapak melintang di batang yang lebih pendek; pada model lama di bagian atas busa, tepat di bawah lubang); rancangan isometrik disebut meningkatkan keterulangan | seas.upenn.edu/~belab/equipment/Biopac_sensors/SS25LA_hand_dynamometer.pdf dan biopac.com/?p=9303 |
| PP1 | Listing penjual (IndiaMART), push-pull aluminium berbasis strain gauge untuk dua tangan: 0-100 kgF, diameter pegangan 25 mm, 114 x 217 x 38 mm, 1,1 kg. Kualitas sumber rendah | m.indiamart.com/proddetail/push-pull-dynamometer-7472334988.html |
| SP1 | Dynamometer tipe pegas (entri database Rehadat): rumah aluminium, pegangan dapat disetel menurut ukuran tangan, sampai 100 kg | eastin.eu (database Rehadat, entri id-tec 101346.0) |
| WM1 | Listing Walmart: model dial analog pegas berbahan ABS (dial 42 mm); model digital di daftar serupa hanya menyebut kapasitas 90-120 kg tanpa detail mekanis. Hanya konteks pasar | walmart.com (listing produk dynamometer genggam) |

### HL5.2 Diskusi komunitas (BUKAN sumber akademik)

| Kode | Isi (parafrase) | Sumber |
|---|---|---|
| FP1 | Utas Arduino Forum tentang kalibrasi load cell straight-bar untuk dynamometer genggam: (a) kapasitas 20 kg terlalu kecil untuk genggam, disarankan 50-100 kg; (b) load cell dibaut di kedua ujung ke batang kaku, lalu beban berbobot diketahui digantung di titik genggam untuk kalibrasi; (c) load cell mengukur deformasi, bukan gaya langsung, dan menambah batang kaku mengubah kekakuan sistem sehingga `calibration_factor` harus dikalibrasi ulang setelah dirakit; (d) dua pendekatan kalibrasi: beban acuan diketahui, atau perbandingan statistik terhadap alat referensi | forum.arduino.cc/t/calibrating-a-straight-bar-load-cell/501923 |

## HL6. Riwayat versi

- v21 (18 Des. 2026): pengaturan cetak dibetulkan ke yang benar-benar dicetak (5 dinding, infill 80 %, bukan 100 %); berkas STL ditambahkan di `stl/`.
- v20 (16 Des. 2026): ditulis ulang untuk versi akhir tekan telapak; desain pelat diringkas menjadi riwayat (HL4); `asumsi.md`, gambar SVG pelat, dan `generate_drawings.py` dihapus.
- v19 (17 Nov. 2026): desain pelat disetujui.
- v1-v18 (Okt.-Nov. 2026): desain pelat, gambar, dan hitungan kekakuan; lihat riwayat Git.
