// [env:esp32dev]
// platform = espressif32
// board = esp32dev
// framework = arduino
// monitor_speed = 115200
// lib_deps = bodmer/TFT_eSPI@^2.5.43

// build_flags =
//     -DUSER_SETUP_LOADED=1
//     -DILI9488_DRIVER=1
//     -DTFT_MOSI=23
//     -DTFT_SCLK=18
//     -DTFT_CS=15
//     -DTFT_DC=2
//     -DTFT_RST=4
//     -DLOAD_GLCD=1
//     -DLOAD_FONT2=1
//     -DLOAD_FONT4=1
//     -DSPI_FREQUENCY=27000000
//     -DTFT_MISO=19
//     -DTOUCH_CS=21
//     -DSPI_READ_FREQUENCY=16000000
//     -DSPI_TOUCH_FREQUENCY=2500000


#include <Arduino.h>
#define CLK 18
#define CS 21
#define DIN 23
#define DO 19

int readTouch(uint8_t cmd)
{
  int v = 0;
  digitalWrite(CS, LOW);
  for (int i = 0; i < 24; i++)
  {
    digitalWrite(DIN, i < 8 ? (cmd >> (7 - i)) & 1 : 0);
    delayMicroseconds(5);
    digitalWrite(CLK, HIGH);
    delayMicroseconds(5);
    if (i >= 9 && i <= 20)
      v = (v << 1) | digitalRead(DO);
    digitalWrite(CLK, LOW);
  }
  digitalWrite(CS, HIGH);
  return v;
}

void setup()
{
  Serial.begin(115200);
  pinMode(15, OUTPUT);
  digitalWrite(15, HIGH); // display off the bus
  pinMode(CLK, OUTPUT);
  pinMode(DIN, OUTPUT);
  pinMode(CS, OUTPUT);
  digitalWrite(CS, HIGH);
  pinMode(DO, INPUT);
  pinMode(27, INPUT_PULLUP);
}

void loop()
{
  Serial.printf("%s  x=%d  y=%d\n", digitalRead(27) ? "idle" : "PRESSED",
                readTouch(0xD0), readTouch(0x90));
  delay(300);
}
