/*
 * akshara_u8g2.ino — render Kannada from a font baked into flash on a U8G2 display.
 *
 * Change the U8G2 constructor below to match your display and wiring.
 *
 * ── Required libraries ────────────────────────────────────────────────────────
 *   Akshara  (this library)
 *   U8g2     (olikraus)
 */

#include <U8g2lib.h>
#include <Akshara.h>
#include <fonts/kannada/noto_kannada_regular_16px.h>

static const char SAMPLE_TEXT[] = "ಕನ್ನಡ ಭಾಷೆ";

// ── Display instance ──────────────────────────────────────────────────────────
// Adjust to match your hardware. See https://github.com/olikraus/u8g2/wiki/u8g2setupcpp
U8G2_SSD1306_128X64_NONAME_F_HW_I2C display(U8G2_R0, /* reset= */ U8X8_PIN_NONE);

static void blit_u8g2(int16_t x, int16_t y, const uint8_t *bitmap,
                       uint16_t w, uint16_t h, uint8_t bpp, void *ud) {
    U8G2 *u8g2 = (U8G2 *)ud;
    if (bpp == 1)
        u8g2->drawBitmap(x, y, (w + 7) / 8, h, bitmap);
}

void setup() {
    Serial.begin(115200);
    display.begin();

    akshara_ctx_t ctx;
    // NULL read callback: font data is a const byte array already in flash.
    int err = akshara_init(&ctx, NULL, blit_u8g2,
                           (void *)NOTO_KANNADA_REGULAR_16PX, &display);
    if (err != AKS_OK) { Serial.print("akshara_init: "); Serial.println(err); return; }

    display.clearBuffer();
    akshara_render(&ctx, 0, 16, SAMPLE_TEXT);
    display.sendBuffer();

    Serial.println("Done.");
}

void loop() {}
