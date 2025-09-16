// =====================================================================
// TGCheckm8 A5 — Clean Base Sketch (modern USB Host Shield library)
// Folder name == file name (checkm8-a5-master.ino) for arduino-cli
// =====================================================================

// This define will be auto-patched by your tool before compile:
#ifndef TARGET_CPID
#define TARGET_CPID 0x8940
#endif

#include <Arduino.h>
#include <Usb.h>       // From "USB_Host_Shield_Library_2.0"

// --- USB Host Shield 2.0 modern API compatibility shim ----------------
// Some older A5 sketches used Usb.ctrlReq_SETUP(...). The modern lib uses
// Usb.ctrlReq(..., dataPtr). This macro lets legacy calls compile unchanged.
#ifndef TG_CHECKM8_USB_SHIM
#define TG_CHECKM8_USB_SHIM
#define ctrlReq_SETUP(addr, ep, bmReqType, bRequest, wValLo, wValHi, wIndex, nbytes) \
    ctrlReq((addr), (ep), (bmReqType), (bRequest), (wValLo), (wValHi), (wIndex), (nbytes), nullptr)
#endif
// ----------------------------------------------------------------------

USB Usb;  // Global USB Host object (MAX3421E driver within the library)

// Simple helper: send an OUT transfer of 'len' bytes from 'buf' to addr=0, ep=0
// Returns USB::rcode (0 == success)
static uint8_t send_out(const uint8_t* buf, uint16_t len) {
  // outTransfer(addr, ep, nbytes, data)
  return Usb.outTransfer(0, 0, len, const_cast<uint8_t*>(buf));
}

static void wait_ms(uint16_t ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {
    Usb.Task();  // keep USB state machine alive during waits
    delay(1);
  }
}

void setup() {
  // Serial first for stable logging
  Serial.begin(115200);
#if defined(USBCON)
  // If a board’s core needs this, you can leave a small delay
  delay(50);
#endif

  Serial.println();
  Serial.println(F("=== TGCheckm8 A5 — Clean Base (modern USB Host Shield) ==="));
  Serial.print(F("TARGET_CPID = 0x"));
  Serial.println(TARGET_CPID, HEX);

  // Initialize USB Host Shield
  if (Usb.Init() == -1) {
    Serial.println(F("USB Host Shield init FAILED"));
    // You can retry a few times if you wish
    for (int i = 0; i < 3; ++i) {
      wait_ms(200);
      if (Usb.Init() != -1) break;
    }
  } else {
    Serial.println(F("USB Host Shield init OK"));
  }

  // Give the USB task some time to settle
  for (int i = 0; i < 50; ++i) {
    Usb.Task();
    delay(2);
  }

  Serial.println(F("Setup complete. Ready."));
}

void loop() {
  // Keep the USB host state machine running
  Usb.Task();

  // ------------------------------------------------------------------
  // TODO: Place your A5 DFU detection / control sequence / payload here.
  // Use the modern API:
  //   Usb.ctrlReq(addr, ep, bmReqType, bRequest, wValueLo, wValueHi, wIndex, nbytes, dataPtr);
  // Examples (setup-only, no data buffer):
  //   uint8_t r = Usb.ctrlReq(0, 0, 0x21, 1, 0, 0, 0, 0x40, nullptr);
  //   Serial.print(F("ctrlReq SETUP only, r=")); Serial.println(r, HEX);
  //
  // For OUT transfers:
  //   uint8_t tmp[0x40] = {0};
  //   r = send_out(tmp, sizeof(tmp));
  //   Serial.print(F("OUT 0x40, r=")); Serial.println(r, HEX);
  //
  // Remember to call Usb.Task() frequently to keep the host alive.
  // ------------------------------------------------------------------

  // Throttle loop a touch to avoid spamming logs
  delay(10);
}
