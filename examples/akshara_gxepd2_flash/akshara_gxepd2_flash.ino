/*
 * akshara_gxepd2_flash.ino — render Kannada from a font baked into flash.
 *
 * The font header is pre-generated and included directly. No SD card needed.
 * Generate updated headers with:
 *   just script=kannada pack
 *   just gen-headers
 *
 * ── Required libraries ────────────────────────────────────────────────────────
 *   Akshara  (this library)
 *   GxEPD2   (ZinggJM)
 */

#include <GxEPD2_BW.h>
#include <Akshara.h>
#include <fonts/kannada/noto_kannada_regular_22px.h>

static const char SAMPLE_TEXT[] = "ಕನ್ನಡ ಭಾಷೆ";

// ── Pin definitions (ESP32-C3) ────────────────────────────────────────────────
static const int EPD_CS   = 3;
static const int EPD_DC   = 2;
static const int EPD_RST  = 1;
static const int EPD_BUSY = 0;
static const int EPD_SCK  = 4;
static const int EPD_MOSI = 6;
static const int EPD_MISO = -1;

GxEPD2_BW<GxEPD2_290_BS, GxEPD2_290_BS::HEIGHT>
    display(GxEPD2_290_BS(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

static void blit_gxepd2(int16_t x, int16_t y, const uint8_t *bitmap,
                         uint16_t w, uint16_t h, uint8_t bpp, void *ud) {
    Adafruit_GFX *gfx = (Adafruit_GFX *)ud;
    if (bpp == 1)
        gfx->drawBitmap(x, y, bitmap, (int16_t)w, (int16_t)h, GxEPD_BLACK);
}

void setup() {
    Serial.begin(115200);
    display.init(115200);
    display.setRotation(1);  // landscape: 296 × 128

    akshara_ctx_t ctx;
    // NULL read callback: font data is a const byte array already in flash.
    int err = akshara_init(&ctx, NULL, blit_gxepd2,
                           (void *)NOTO_KANNADA_REGULAR_22PX, &display);
    if (err != AKS_OK) { Serial.print("akshara_init: "); Serial.println(err); return; }

    display.setFullWindow();
    display.firstPage();
    do {
        display.fillScreen(GxEPD_WHITE);
        akshara_render(&ctx, 10, 10, SAMPLE_TEXT);
    } while (display.nextPage());

    Serial.println("Done.");
}

void loop() {}
