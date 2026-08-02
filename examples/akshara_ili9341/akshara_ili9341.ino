/*
 * akshara_ili9341.ino — render Kannada from a font baked into flash on an ILI9341.
 *
 * ── Required libraries ────────────────────────────────────────────────────────
 *   Akshara          (this library)
 *   Adafruit_ILI9341 (Adafruit)
 *   Adafruit_GFX     (Adafruit)
 */

#include <Adafruit_ILI9341.h>
#include <Akshara.h>
#include <fonts/kannada/noto_kannada_regular_22px.h>

static const char SAMPLE_TEXT[] = "ಕನ್ನಡ ಭಾಷೆ";

// ── Pin definitions (ESP32-C3) ────────────────────────────────────────────────
static const int TFT_CS  = 5;
static const int TFT_DC  = 2;
static const int TFT_RST = 1;

Adafruit_ILI9341 display(TFT_CS, TFT_DC, TFT_RST);

static void blit_ili9341(int16_t x, int16_t y, const uint8_t *bitmap,
                          uint16_t w, uint16_t h, uint8_t bpp, void *ud) {
    Adafruit_GFX *gfx = (Adafruit_GFX *)ud;
    if (bpp == 1)
        gfx->drawBitmap(x, y, bitmap, (int16_t)w, (int16_t)h, ILI9341_BLACK);
}

void setup() {
    Serial.begin(115200);
    display.begin();
    display.setRotation(1);  // landscape: 320 × 240
    display.fillScreen(ILI9341_WHITE);

    akshara_ctx_t ctx;
    // NULL read callback: font data is a const byte array already in flash.
    int err = akshara_init(&ctx, NULL, blit_ili9341,
                           (void *)NOTO_KANNADA_REGULAR_22PX, &display);
    if (err != AKS_OK) { Serial.print("akshara_init: "); Serial.println(err); return; }

    akshara_render(&ctx, 10, 10, SAMPLE_TEXT);
    Serial.println("Done.");
}

void loop() {}
