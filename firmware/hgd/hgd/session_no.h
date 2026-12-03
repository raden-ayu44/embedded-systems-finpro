// session_no.h - nomor sesi yang tidak pernah kembali ke 1 (disimpan di flash ESP32).
//
// Nomor di RAM hilang saat alat mati. Karena itu nomor terakhir disimpan di NVS (Non-Volatile
// Storage): bagian kecil flash ESP32 untuk pasangan nama-nilai, yang tetap ada tanpa listrik.
// Library Preferences (bawaan core Arduino-ESP32) membaca dan menulisnya.
// Nomor kembali ke 1 hanya bila seluruh flash dihapus ("Erase All Flash" = Enabled saat upload)
// atau papan ESP32 diganti. Upload biasa tidak menghapus NVS.
#pragma once
#include <Arduino.h>

// Ambil nomor sesi berikutnya: baca nomor terakhir dari flash, tambah 1, simpan, kembalikan.
// Dipanggil sekali tiap sesi baru (nyala, RESTART, reset total, keluar dari GAGAL SIMPAN).
uint16_t sessionNoNext();
