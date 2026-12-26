#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

// Try this first if Adafruit SSD1306 stayed blank:
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/U8X8_PIN_NONE, /* clock=*/22, /* data=*/21);

// If your panel is actually SSD1306 128x64, test this instead:
// U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE, /* clock=*/ 22, /* data=*/ 21);

void setup()
{
  Serial.begin(115200);
  Wire.begin(21, 22);
  u8g2.setI2CAddress(0x3C * 2); // U8g2 expects 8-bit address
  u8g2.begin();
}

void loop()
{
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB08_tr);
  u8g2.drawStr(0, 16, "0.96 OLED WORKING!");
  u8g2.drawFrame(0, 24, 128, 36);
  u8g2.drawStr(8, 46, "Addr: 0x3C");
  u8g2.sendBuffer();
  delay(1000);
}
