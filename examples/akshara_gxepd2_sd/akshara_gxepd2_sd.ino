/*
 * akshara_gxepd2_sd.ino — render Kannada from a font file on an SD card.
 *
 * Loads the .aks file at runtime, so all packed sizes are available without
 * consuming flash. The example renders the sample text once at each size
 * embedded in the file, stacked top-to-bottom.
 *
 * ── Prepare the SD card ───────────────────────────────────────────────────────
 *   Download a pre-built .aks file from the main repo:
 *     https://github.com/vagarthgaurav/akshara/tree/main/fonts/generated
 *
 *   Copy the downloaded .aks file to the root of a FAT-formatted SD card
 *   and rename it to /noto_kannada_regular.aks.
 *
 * ── Required libraries ────────────────────────────────────────────────────────
 *   Akshara  (this library)
 *   GxEPD2   (ZinggJM)
 *   SD       (built-in)
 */

#include <GxEPD2_BW.h>
#include <SD.h>
#include <Akshara.h>

static const int  SD_CS        = 10;
static const char FONT_FILE[]  = "/noto_kannada_regular.aks";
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

static int read_sd(uint32_t offset, uint8_t *buf, uint32_t size, void *ud) {
    File *f = (File *)ud;
    if (!f->seek(offset)) return AKS_ERR_IO;
    return (f->read(buf, size) == size) ? AKS_OK : AKS_ERR_IO;
}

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

    if (!SD.begin(SD_CS)) { Serial.println("SD init failed"); return; }

    File font_file = SD.open(FONT_FILE, FILE_READ);
    if (!font_file) { Serial.print("Cannot open "); Serial.println(FONT_FILE); return; }

    akshara_ctx_t ctx;
    int err = akshara_init(&ctx, read_sd, blit_gxepd2, &font_file, &display);
    if (err != AKS_OK) { Serial.print("akshara_init: "); Serial.println(err); return; }

    // Render the sample text once at every size packed in the file.
    aks_size_info_t sizes[8];
    int n = akshara_get_sizes(&ctx, sizes, 8);
    if (n < 0) { Serial.print("akshara_get_sizes: "); Serial.println(n); return; }

    display.setFullWindow();
    display.firstPage();
    do {
        display.fillScreen(GxEPD_WHITE);

        int16_t y = 4;
        for (int i = 0; i < n; i++) {
            if (akshara_select_size(&ctx, sizes[i].size_px, sizes[i].weight) != AKS_OK)
                continue;
            akshara_render(&ctx, 10, y, SAMPLE_TEXT);
            y += sizes[i].size_px + 4;
        }
    } while (display.nextPage());

    font_file.close();
    Serial.println("Done.");
}

void loop() {}
