# KiCad: berkas PCB hgd-v1 (v9)
**Proyek akhir - embedded system**

Folder ini adalah pusat semua berkas yang berkaitan dengan KiCad untuk PCB hand grip dynamometer. Daftar komponen, nama part resmi, dan nama simbol/footprint tiap komponen ada di [../pcb_netlist.xlsx](../pcb_netlist.xlsx) (sheet Komponen dan Modul luar PCB); desain dan keputusannya di [../desain-pcb-hgd.md](../desain-pcb-hgd.md).

## Struktur folder

| Jalur | Isi | Status |
|---|---|---|
| `README.md` | Hub ini: isi folder, simbol dan footprint yang dipakai, kaitan ke berkas lain | Ada |
| `proyek/` | Berkas proyek KiCad (`.kicad_pro`, `.kicad_sch`, `.kicad_pcb`) | Ada: `hgd-v1.kicad_pro` (12 Nov. 2026; folder keluaran Gerber `gerber/`, STEP `hgd-v1.step`; uji beda-pustaka diatur ignore); `hgd-v1.kicad_pcb` (12 Nov. 2026: garis silkscreen footprint dirapikan dan D2 digeser 0,52 mm; 26 Okt. 2026: tiga belokan 45° dan via dijauhkan dari tepi, posisi footprint tetap, 56 via jahit GND, silkscreen tiga baris di kedua sisi "Kelompok 01 / Digital Hand Grip / Dynamometer", stackup FR4 1,6 mm; model 3D DevKit tertanam di berkas, `kicad-embed://`, tanpa jalur lokal); `hgd-v1.kicad_sch` (judul "Digital Hand Grip Dynamometer", 19 Okt. 2026; D2/R2, 24 no-connect, `PWR_FLAG`; ERC 0 error); `hgd-v1.step` (model 3D rakitan dari papan 12 Nov. 2026, Revision 2, untuk Fusion; tanpa dua soket 1x15 DevKit, yang tidak memengaruhi desain housing). Salinan verbatim `hgd-v1-verbatim.kicad_pcb` (17 Okt., hanya untuk menampilkan soket di 3D) dihapus 27 Okt. 2026 |
| `pdf/` | Keluaran PDF skema | Ada: `skema-hgd-v1.pdf` (26 Okt. 2026) |
| `gerber/` | Keluaran produksi (Gerber, bor) | Ada: [`gerber/Gerber_Kelompok-01_hgd-v1.zip`](gerber/Gerber_Kelompok-01_hgd-v1.zip), ZIP Revision 2 persis seperti yang dikumpulkan 12 Nov. 2026 dan diteruskan ke pabrik (7 Gerber, job file, `PTH.drl`, `NPTH.drl`, 2 peta bor PDF). Dimasukkan ke repo setelah PCB disetujui |

Pustaka standar KiCad (Device, Connector_Generic, Switch, LED_THT, dan lainnya) dipakai apa adanya dan tidak disalin ke sini.

## Simbol dan footprint yang dipakai

Proyek KiCad `hgd-v1` memakai simbol dan footprint DevKit dari SnapEDA ("ESP32-DEVKIT-V1" oleh "Do it"; diunduh dari snapeda.com) dan pustaka standar KiCad untuk komponen lain; modul HX711, LCD, dan level shifter diwakili soket standar J1-J4. Pustaka kustom proyek tidak dibuat karena tidak diperlukan.

## Catatan pemakaian

- Nama pustaka standar di `pcb_netlist.xlsx` ditulis dari pustaka KiCad yang umum; cocokkan dengan yang benar-benar ada di instalasi Anda (nama bisa berbeda antar versi KiCad).
- Skema KiCad `hgd-v1` sudah diperiksa (15 Okt. 2026): netlist benar, termasuk kedua GND DevKit. Pembersihan berkas PCB sebelum gerber ada di Bagian 8.3 [../desain-pcb-hgd.md](../desain-pcb-hgd.md).
- **Skema dan PCB v1 selesai (17 Okt. 2026; versi akhir 26 Okt. 2026; revisi 12 Nov. 2026), disetujui; Gerber Revision 2 diteruskan ke pabrik; papan tiba 25 Nov. 2026 dan papan nomor 1 disolder 2 Des. 2026.** Di `proyek/`: `hgd-v1.kicad_pro`, `hgd-v1.kicad_sch` (ERC 0 error), `hgd-v1.kicad_pcb` (DRC 0 error, tanpa pengecualian; paritas skema-PCB 0 beda), `hgd-v1.step` (12 Nov. 2026). Gerber v1 diekspor ulang 12 Nov. 2026 dan dicek di JLCDFM, ada di [`gerber/Gerber_Kelompok-01_hgd-v1.zip`](gerber/Gerber_Kelompok-01_hgd-v1.zip). Setelan KiCad langkah demi langkah: Bagian 8.5 [../desain-pcb-hgd.md](../desain-pcb-hgd.md). Daftar Assign Footprints: Bagian 8.1a [../desain-pcb-hgd.md](../desain-pcb-hgd.md). Langkah kerja: [../log-kerja-kicad-hgd.md](../log-kerja-kicad-hgd.md).
