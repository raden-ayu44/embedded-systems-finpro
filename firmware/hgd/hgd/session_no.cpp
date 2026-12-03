// session_no.cpp - lihat session_no.h.
#include "session_no.h"
#include <Preferences.h>

static uint16_t lastNo = 0;   // nomor terakhir di RAM: cadangan bila flash tidak bisa dibaca/ditulis

uint16_t sessionNoNext() {
  Preferences prefs;
  bool opened = prefs.begin("hgd", false);      // ruang nama "hgd"; false = boleh menulis
  if (opened) {
    uint16_t saved = prefs.getUShort("sesi", 0);   // 0 = belum pernah disimpan -> sesi pertama = 1
    if (saved > lastNo) lastNo = saved;
  }
  lastNo++;
  if (lastNo == 0) lastNo = 1;                  // meluap setelah 65535 sesi: 0 tidak dipakai

  // Disimpan SEBELUM nomornya dipakai: bila listrik mati di tengah sesi, nyala berikutnya mendapat
  // nomor baru, jadi dua sesi tidak pernah memakai nomor yang sama. Akibatnya nomor boleh
  // lompat (alat dinyalakan tanpa mengukur). Menulis sekali per sesi jauh di bawah batas umur flash.
  bool saved = opened && prefs.putUShort("sesi", lastNo) == sizeof(uint16_t);
  if (opened) prefs.end();
  if (!saved) {
    // Alat tetap bisa mengukur; nomor hanya naik selama alat menyala.
    Serial.println("[SESI] PERINGATAN: nomor sesi tidak tersimpan di flash, bisa terulang setelah alat mati");
  }
  return lastNo;
}
