# Bluetooth Controlled Smart Fan

## Project Overview

This project controls a fan wirelessly using Bluetooth commands from a mobile phone. The Arduino receives a character through a Bluetooth serial module and switches a relay to turn the fan ON or OFF. An ST7735 TFT display shows the fan status.

## Features

- Wireless ON/OFF control through Bluetooth serial commands
- Relay-based fan switching
- TFT display showing `Fan ON` or `Fan OFF`
- Simple embedded-system control using Arduino

## Components identified from the supplied code

- Arduino board compatible with `SoftwareSerial` (the pin mapping is suitable for an Arduino UNO-style setup)
- Bluetooth serial module (for example, HC-05 or HC-06; exact model is not specified in the supplied code)
- Relay module
- Fan and suitable external fan power supply
- ST7735 TFT display
- Jumper wires

## Pin Connections

### Bluetooth serial module

| Bluetooth module | Arduino |
|---|---|
| TXD | D2 (Arduino SoftwareSerial RX) |
| RXD | D6 (Arduino SoftwareSerial TX) |
| GND | GND |
| VCC | According to the module's rated input |

Important: Bluetooth module RX pins are often 3.3V logic. Use a suitable level shifter or voltage divider from Arduino D6 to the module RX if required by your module. Check its datasheet.

### Relay module

| Relay module | Arduino |
|---|---|
| IN | D8 |
| VCC | According to relay module rating |
| GND | GND |

The supplied sketch uses an active-low relay: D8 HIGH means fan OFF; D8 LOW means fan ON.

### ST7735 TFT display

| TFT pin | Arduino UNO-style SPI connection |
|---|---|
| CS | D5 |
| DC / A0 | D4 |
| RST | D3 |
| MOSI / SDA | D11 |
| SCK / SCL | D13 |
| VCC | According to display breakout rating |
| GND | GND |
| LED / BL | According to display breakout |

The supplied sketch uses the hardware SPI pins for MOSI and SCK. The exact TFT breakout pin labels and voltage requirements vary by module.

## Bluetooth Commands

| Character sent | Action |
|---|---|
| `1` | Fan ON |
| `0` | Fan OFF |

Set the Bluetooth serial app/module baud rate to **9600 baud** to match `BT.begin(9600)`.

## Required Arduino Libraries

- Adafruit GFX Library
- Adafruit ST7735 and ST7789 Library

`SoftwareSerial` and `SPI` are included with the Arduino AVR core for supported boards.

## How It Works

1. The phone sends `1` or `0` through the Bluetooth serial connection.
2. The Arduino reads the received character on SoftwareSerial.
3. For `1`, the Arduino drives relay pin D8 LOW and switches the fan ON.
4. For `0`, the Arduino drives relay pin D8 HIGH and switches the fan OFF.
5. The TFT is refreshed to display the current fan state.

## Important Notes / Limitations

- The code displays the text `Bluetooth Connected` as a fixed label. It does not actually detect or verify the Bluetooth connection state.
- The code controls only ON/OFF. It does not implement fan speed control.
- The display drawing uses a 160-pixel width and height. Many ST7735 modules are 128x160; check the actual display dimensions and adjust drawing coordinates if necessary.
- Do not power a fan directly from an Arduino GPIO pin. Use a correctly rated relay module and a suitable, safely enclosed power circuit. Mains-voltage wiring must be handled by a qualified person.
- Confirm relay module active-low/active-high behavior before connecting the fan.
- Confirm the exact Arduino board, Bluetooth module, TFT breakout voltage and pinout before wiring.

## Project Author

Karuppasamy Azhagar  
Electronics and Communication Engineering  
Interests: Embedded Systems | IoT
