#include <SoftwareSerial.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

SoftwareSerial BT(2, 6); // RX, TX

#define RELAY_PIN 8

#define TFT_CS 5
#define TFT_DC 4
#define TFT_RST 3

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

// Draw the fan status on the TFT display.
void drawUI(String status, uint16_t color) {
  tft.fillScreen(ST77XX_BLACK);

  // Outer border
  tft.drawRect(0, 0, 160, 160, ST77XX_WHITE);

  // Header
  tft.fillRect(0, 0, 160, 30, ST77XX_BLUE);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 8);
  tft.print("SMART FAN");

  // Bluetooth label
  tft.setTextSize(1);
  tft.setCursor(10, 40);
  tft.setTextColor(ST77XX_CYAN);
  tft.print("Bluetooth Connected");

  // Fan status
  tft.drawRect(20, 70, 120, 50, ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setTextColor(color);
  tft.setCursor(30, 85);
  tft.print(status);

  // Status indicator
  tft.fillRect(20, 130, 120, 10, color);
}

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH); // Active-low relay: start with fan OFF

  BT.begin(9600);

  tft.initR(INITR_GREENTAB);
  drawUI("Fan OFF", ST77XX_RED);
}

void loop() {
  if (BT.available()) {
    char data = BT.read();

    if (data == '1') {
      digitalWrite(RELAY_PIN, LOW); // Relay ON
      drawUI("Fan ON", ST77XX_GREEN);
    }

    if (data == '0') {
      digitalWrite(RELAY_PIN, HIGH); // Relay OFF
      drawUI("Fan OFF", ST77XX_RED);
    }
  }
}
