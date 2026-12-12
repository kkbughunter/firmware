#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

#define TFT_CS 5
#define TFT_RST 4
#define TFT_DC 2

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

struct ColorSwatch
{
  const char *name;
  uint16_t color;
};

ColorSwatch solidColors[] = {
    {"RED", ST77XX_RED},
    {"GREEN", ST77XX_GREEN},
    {"BLUE", ST77XX_BLUE},
    {"YELLOW", ST77XX_YELLOW},
    {"CYAN", ST77XX_CYAN},
    {"MAGENTA", ST77XX_MAGENTA},
    {"WHITE", ST77XX_WHITE},
    {"BLACK", ST77XX_BLACK}};

const int numColors = sizeof(solidColors) / sizeof(solidColors[0]);

void showSolidScreen(const char *label, uint16_t bgColor)
{
  tft.fillScreen(bgColor);

  // Pick contrasting text and box colors
  uint16_t fgColor = (bgColor == ST77XX_WHITE || bgColor == ST77XX_YELLOW || bgColor == ST77XX_CYAN)
                         ? ST77XX_BLACK
                         : ST77XX_WHITE;

  tft.drawRect(2, 2, tft.width() - 4, tft.height() - 4, fgColor);
  tft.setTextColor(fgColor);
  tft.setTextSize(2);
  tft.setCursor(12, tft.height() / 2 - 8);
  tft.println(label);
}

void showColorBars()
{
  uint16_t bars[] = {
      ST77XX_RED,
      ST77XX_GREEN,
      ST77XX_BLUE,
      ST77XX_YELLOW,
      ST77XX_CYAN,
      ST77XX_MAGENTA,
      ST77XX_WHITE,
      ST77XX_BLACK};
  const int barCount = sizeof(bars) / sizeof(bars[0]);
  int barWidth = tft.width() / barCount;

  tft.fillScreen(ST77XX_BLACK);
  for (int i = 0; i < barCount; i++)
  {
    int x = i * barWidth;
    int w = (i == barCount - 1) ? (tft.width() - x) : barWidth;
    tft.fillRect(x, 0, w, tft.height(), bars[i]);
  }
}

void setup()
{
  Serial.begin(115200);

  // Try INITR_GREENTAB or INITR_REDTAB if colors or edge pixels look shifted
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1); // 160x128 landscape; change to 0 or 2 for 128x160 portrait
}

void loop()
{
  for (int i = 0; i < numColors; i++)
  {
    showSolidScreen(solidColors[i].name, solidColors[i].color);
    delay(1200);
  }

  showColorBars();
  delay(2500);
}
