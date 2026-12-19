# Hand grip dynamometer

Design and documentation for a hand grip strength meter, made for an embedded system course project. The load cell's fixed end is clamped to a table and the user presses its free end with the palm, through a printed PLA spacer; an HX711 digitizes the force, and an ESP32 shows the result on a 16×2 I2C LCD and logs it over USB serial.

- Target range (spec S1): 20 to 70 kgf. In the palm-press setup the load is limited to 40 kg, so the PLA spacer under the fixed end keeps a safety factor of about 3 (see the calibration protocol).
- Parts: ESP32 DevKit V1, HX711 module, CZL 601 80 kg bending-beam load cell, 16×2 I2C LCD (5 V) with a BSS138 4-channel level shifter, push button, LED. Powered from USB only.
- Grip housing (since 18 Nov. 2026, no plates): three PLA parts (5 walls, 80 % infill). Spacer A (14 mm) sits under the fixed end and holds the cable clamp (notch; the zip-tie hole was blocked by print support, so no zip tie is used); Spacer B (14 mm) sits on the free end, with two ridges for the calibration sling, and takes the palm; Clamp_Pad (3 mm) sits under the C-clamp screw. Spacers are joined to the load cell with M6 × 25 stainless flange bolts, no washers.
- Budget: maximum Rp300.000.

**Status (16 Dec. 2026): project finished, permanently frozen after the UAS demo on 16 Dec. 2026.** Documents were cleaned up and a rebuild guide was added on 18 Dec. 2026, and a few figures were corrected on 19 Dec. 2026; firmware and design files did not change. The prototype runs on the PCB inside the printed housings, calibrated.
- **Firmware 1.4.1** (`firmware/hgd/hgd/`): the UTS firmware plus the final-project changes: session number kept in flash, version number, calibration scale and zero, 40 kg force limit, four new LCD texts, and a fault during the rest no longer discards the trial. In 1.4.1 the rest countdown is redrawn every 500 ms again, exactly as in the UTS version. 1.4.0 was tested on the board on 4 and 8 Dec. 2026; 1.4.1 was tested on the board during the UAS demo on 16 Dec. 2026 (a full session saved, every line acknowledged). Details: `firmware/alur-program-hgd.md` section 19.
- **Calibration** (4 Dec. 2026): 6 points 0-6 kg, two series, scale −42 192 counts/kg, R² 0.99999, largest point error 10 g against the fitted line and 21 g as shown on the device (the firmware does not use the line's intercept). Check on 8 Dec. 2026: a 5 kg lab weight in its bag reads 20 g more, which is the weight of the bag, so the weight itself reads correctly. Above 6 kg the line is extrapolated; palm-press check against a bathroom scale up to about 17 kg within 3.5 %.
- **Hardware:** PCB `hgd-v1` (board 1) soldered on 2 Dec. 2026, rails 3V3 3.29 V and VIN 5.0 V; electronics housing and palm-press parts (Spacer A, Spacer B, Clamp_Pad, PLA) assembled. The short lab-stock push button is pressed through the lid with a pen tip. On 15 Dec. 2026 the cause of the occasional HX711 faults was found (the unsheathed load cell wires inside the housing were pulled and rubbed) and fixed with a cable tie on the cable jacket.
- **Laptop logger:** `laptop/logger.py` writes one CSV folder per session (results, grip traces, faults), tagged with a numeric participant code, answers ACK/NAK, and reconnects after a USB unplug. Lab sessions on 4, 8 and 15 Dec. 2026 and the UAS demo on 16 Dec. 2026 were saved completely (all lines ACK).
- **Limits of the prototype:** palm press while standing instead of a seated grip, no aluminium plates, 40 kg limit, total current not measured (no USB tester in the lab).

If two documents disagree, the current status is in `catatan-proyek-hgd.md` section 15 and the newest dated entry wins.

Documents are written in Indonesian.

## Mulai di sini: firmware dan purwarupa

Urutan baca untuk memahami purwarupa (firmware, logger, layar), dari nol. Firmware di repo adalah versi akhir 1.4.1 (diuji di papan dan dibekukan 16 Des. 2026); perubahan sejak UTS tercatat di Bagian 19 alur program.

1. `README.md` (berkas ini): gambaran dan status.
2. [`catatan-proyek-hgd.md`](catatan-proyek-hgd.md): **hanya** gambaran proyek (Bagian 1), tujuan dan spesifikasi target S1-S5 (Bagian 2), fungsi perangkat (Bagian 6), riwayat keputusan (Bagian 14), dan status (Bagian 15). Bagian lain (sumber, anggaran, risiko, audit) tidak diperlukan untuk memahami firmware.
3. [`firmware/alur-program-hgd.md`](firmware/alur-program-hgd.md) **Bagian 1-13 dan 19**: arsitektur, struktur data, konstanta, fungsi, state machine, HX711, logging, antarmuka, uji, build, memori; Bagian 19 = perubahan firmware sejak UTS (1.1.0-1.4.1). Bagian 15 = peta dasar teori tiap keputusan.
4. [`firmware/teks-lcd-hgd.md`](firmware/teks-lcd-hgd.md): semua layar LCD persis seperti dicetak firmware.
5. Kode firmware di [`firmware/hgd/hgd/`](firmware/hgd/hgd/) (mulai dari `hgd.ino`, lalu `config.h`, `types.h`, `fsm.cpp`). Folder ini berisi firmware akhir 1.4.1; versi UTS tersimpan di riwayat Git (27 Okt. 2026).
6. [`laptop/logger.py`](laptop/logger.py): pencatat di laptop (CSV, ACK/NAK).
7. [`laptop/panduan-menjalankan-hgd.md`](laptop/panduan-menjalankan-hgd.md): cara menjalankan dari nol di laptop mana pun (pasang, flash, logger, uji bench satu sesi, buka CSV, grafik genggaman).

**Istilah yang perlu diketahui sebelum membaca:**

- **Genggam** = tekanan telapak pada ujung bebas load cell. Nama lama dari rencana awal dua pelat, yang tidak dipakai.
- **Nama state** di dokumen berbahasa Indonesia, di kode berbahasa Inggris: `SIAP` = `READY`, `GENGGAM` = `GRIP`, `HITUNG` = `COMPUTE`, `RESPON_ISTIRAHAT` = `REST`, `RINGKASAN` = `SUMMARY`, `ERROR` = `FAULT`, `GAGALSIMPAN` = `SAVE_FAILED`. Nama lain ada di Bagian 1.4a alur program.
- **Tare** = menolkan bacaan. **Plateau** = lima sampel terakhir stabil (selisih ≤ 0,5 kg); LED menyala. **`ref`** = hasil satu percobaan. **TAP / TAHAN** = tombol ditekan sebentar / ditahan 1,5 detik.
- **"Langkah 6d", S1, U9, X21, P13** dan kode sejenis dijelaskan di Bagian 1.4b alur program.
- **Target dan hasil berbeda:** 20-70 kg dan posisi duduk adalah target proposal; hasil akhirnya ada di Bagian 9.1 catatan proyek.

**Tidak diperlukan untuk memahami firmware:** `housing-load-cell/`, `housing-elektronik/`, `kalibrasi/` (hasil kalibrasi 4 Des. 2026 ada di Bagian 8.10 alur program), `sitasi/`, PDF datasheet di `datasheet/pdf/`, dan sketsa uji lama di `firmware/sketches/` (hanya untuk uji modul awal).

**Ingin membuat alat yang sama dari nol?** Ikuti [`membuat-ulang-hgd.md`](membuat-ulang-hgd.md): urutan lengkap dari menyalin repo, membeli komponen, PCB, cetak 3D, solder, nyala pertama, firmware, sampai kalibrasi ulang.

## Start here

[`catatan-proyek-hgd.md`](catatan-proyek-hgd.md) is the main project notes and the index to everything else: requirements, specification, BOM, risks, schedule, decisions and changelog. To build another unit, follow [`membuat-ulang-hgd.md`](membuat-ulang-hgd.md).

## Folders

| Folder | Contents |
|---|---|
| [`firmware/`](firmware/) | `hgd/`: the main ESP32 firmware (PlatformIO project; the sketch folder `hgd/hgd/` also opens in Arduino IDE and is the firmware ZIP); `alur-program-hgd.md`: program flow for the ESP32 firmware and the laptop-side logger (data, constants, functions, state machine, logging, tests, build); `teks-lcd-hgd.md`: every LCD screen exactly as the firmware prints it; `protokol-uji-bench-hgd.md`: bench test procedure and results; `sketches/` holds the early test sketches (pin loopback, LCD, HX711, button and LED, and the combined bench test) |
| [`laptop/`](laptop/) | `logger.py`: laptop-side logger (Python 3 + pyserial): reads the ESP32 log lines over USB serial, writes one CSV folder per session, replies ACK/NAK; `plot_grip.py` and `plot_session.py`: force-time graphs from the grip CSV, one per trial with the ref window zoomed, and the whole session in sequence and overlapped (pandas + matplotlib, laptop or Google Colab); `panduan-menjalankan-hgd.md`: step-by-step guide to install, flash, run the logger, do a one-session bench test and open the CSV files on any Windows laptop |
| [`pcb/`](pcb/) | `desain-pcb-hgd.md` (schematic and PCB design), `pcb_netlist.xlsx` (components with official part names, KiCad symbols and footprints, netlist), `gambar/` (placement drawing, SVG), and [`kicad/`](pcb/kicad/README.md), the hub for KiCad files (project, 3D model `proyek/hgd-v1.step`, schematic PDF, Gerber ZIP in `gerber/`) |
| [`housing-load-cell/`](housing-load-cell/) | Final grip housing design (palm press: Spacer A with cable clamp, Spacer B, Clamp_Pad) and a short history of the earlier plate design; in `fusion/`: Fusion 360 parameters, work instructions and the model `load_cell_housing.step`; in `stl/`: the three printed parts as they were printed |
| [`housing-elektronik/`](housing-elektronik/) | Electronics housing design (LCD on the lid, shrink compensation, print rules), Fusion 360 parameters, instructions and the model `electronics_housing_lipped.step` in `fusion/`, drawings in `gambar/` (SVG, plus the Fusion PDF drawing and exploded view), and the printed `Body.stl` and `Lid.stl` in `stl/` |
| [`kalibrasi/`](kalibrasi/) | Calibration protocol v7 (palm press, 0–6 kg bag calibration done on 4 Dec 2026, force and pressure calculation; results in section 8.10 of the program-flow document), `hgd_perhitungan.xlsx` (electrical calculations and the calibration regression, with formulas), dumbbell dimensions, calibration pictures and the free-body diagram in `gambar/` (PNG) |
| [`pengukuran/`](pengukuran/) | `tabel-pengukuran-hgd.xlsx`: caliper measurements, one tab per component, with official numbers where a datasheet gives them; `e1-noise-hgd.xlsx`: load cell noise test data; `hasil-multimeter-hgd.md`: every multimeter reading in one place, by date; `protokol-arus-rail-hgd.md`: how to measure the current on each rail with one multimeter (results in `pcb/desain-pcb-hgd.md` §5.1), with the breadboard wiring drawing `gambar/wiring-breadboard-hgd.png` (Wokwi, picture only; source `wokwi/diagram.json`) |
| [`datasheet/`](datasheet/) | Datasheet notes per component with the arrival checks; the datasheet PDFs are in `pdf/` |
| [`sitasi/`](sitasi/) | Book and paper notes, local citation codes and the IEEE reference list; the open-access papers are in `pdf/` |

Drawings are SVG or PNG and open in any browser.

## License

Shared as-is for reference. Rights to the datasheets and papers in the `pdf/` folders stay with their publishers and manufacturers.
