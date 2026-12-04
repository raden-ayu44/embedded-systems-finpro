// fault.cpp - lihat fault.h.
#include "fault.h"
#include "button.h"
#include "led.h"
#include "sensor.h"
#include "serial_log.h"

static FaultType active = FAULT_NONE;   // galat yang sedang aktif
static uint32_t enterMs = 0;            // millis() saat masuk FAULT (awal pergantian baris 2)

void faultEnter(FaultType type, uint16_t sessionNo, uint8_t trialNo, uint32_t sessionT0Ms) {
  active = type;
  enterMs = millis();
  buttonReset();       // tekanan yang sedang berlangsung tidak boleh langsung menjadi TAHAN keluar
  // Keadaan aman (R7): pengukuran berhenti dan LED tidak lagi mengikuti genggaman. LED dipakai
  // sebagai tanda galat: kedip cepat 5 Hz terus sampai pengawas menahan tombol (TAHAN) atau
  // reset total, supaya galat terlihat walau layar tidak sedang dilihat.
  ledAlarmStart();
  // raw dan kg ikut dicetak supaya penyebabnya bisa diperiksa (mis. kg = 85 pada OUT_OF_RANGE).
  Serial.printf("[FAULT] %s raw=%ld kg=%.2f\n", faultName(type), (long)sensorRaw(), sensorKg());
  faultLogEvent((uint8_t)type, sessionNo, trialNo, sessionT0Ms);
}

FaultType faultActive() { return active; }

void faultClear() { active = FAULT_NONE; }

void faultDraw(char* l0, char* l1, size_t n, bool fromRest) {
  switch (active) {
    case HX711_TIMEOUT:   snprintf(l0, n, "ERR:HX711 TMOUT");  break;
    case ADC_SATURATED:   snprintf(l0, n, "ERR:ADC SATURASI"); break;
    case OUT_OF_RANGE:    snprintf(l0, n, "ERR:DI LUAR RNTG"); break;
    case READING_INVALID: snprintf(l0, n, "ERR:BACA TDK VLD"); break;
    default:              snprintf(l0, n, "ERR");              break;
  }
  // raw live untuk pengawas: tetap diperbarui tiap LCD_REFRESH_MS selama FAULT, sehingga
  // terlihat kapan sambungan kembali normal (mis. kabel DT dipasang lagi).
  // Bergantian tiap FAULT_PAGE_MS dengan petunjuk keluar: TAHAN 1,5 s = ulangi percobaan ini,
  // atau lanjutkan istirahat bila galat terjadi saat istirahat (hasil percobaan tetap dipakai).
  bool hintPage = ((millis() - enterMs) / FAULT_PAGE_MS) % 2 == 1;
  if (!hintPage)     snprintf(l1, n, "RAW %ld", (long)sensorRaw());
  else if (fromRest) snprintf(l1, n, "Tahan = lanjut");
  else               snprintf(l1, n, "Tahan tmbl=ulang");
}

void faultLogEvent(uint8_t code, uint16_t sessionNo, uint8_t trialNo, uint32_t sessionT0Ms) {
  // Langkah 9: baris HGD,E,... dengan checksum lewat antrean serial_log (menunggu ACK).
  // Bila ACK gagal, galat tetap tampil di LCD dan di serial (Bagian 9.5 butir 4).
  uint32_t secs = (millis() - sessionT0Ms) / 1000;
  logEvent(code, sessionNo, trialNo, secs);
}
