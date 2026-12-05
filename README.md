# Bluetooth-Controlled Smart Fan

An Arduino-based fan control prototype that receives simple ON/OFF commands over a Bluetooth serial connection. A relay module switches the fan, while an ST7735 TFT display presents the current fan state.

## Project Overview

- **Controller:** Arduino-compatible board using SoftwareSerial
- **Wireless interface:** Bluetooth serial module
- **Switching:** Relay module
- **Display:** ST7735 TFT
- **Control:** Mobile Bluetooth serial commands

## Features

- Wireless fan ON/OFF control.
- Character-based Bluetooth commands.
- Relay-based switching.
- TFT status display showing Fan ON or Fan OFF.
- Simple embedded control logic.

## Hardware Components

- Arduino-compatible board (pin mapping follows an UNO-style setup)
- Bluetooth serial module (HC-05 / HC-06 type; exact model is not identified in the source)
- Relay module
- Fan with a suitable external power supply
- ST7735 TFT display
- Jumper wires

## Pin Connections

### Bluetooth Module

| Bluetooth module | Arduino |
|---|---|
| TXD | D2 (SoftwareSerial RX) |
| RXD | D6 (SoftwareSerial TX) |
| GND | GND |
| VCC | As specified for the module |

Check the Bluetooth module's logic-level requirements. Use a suitable level shifter or voltage divider if its RX input is not 5V tolerant.

### Relay Module

| Relay module | Arduino |
|---|---|
| IN | D8 |
| VCC | As specified for the module |
| GND | GND |

The supplied sketch uses active-low relay logic: D8 LOW switches the fan ON and D8 HIGH switches it OFF. Verify the actual relay module behavior before connecting the load.

### ST7735 TFT

| TFT signal | Arduino UNO-style pin |
|---|---|
| CS | D5 |
| DC / A0 | D4 |
| RST | D3 |
| MOSI / SDA | D11 |
| SCK / SCL | D13 |
| VCC / GND | According to module rating |
| LED / BL | According to module rating |

## Bluetooth Commands

| Command | Action |
|---|---|
| `1` | Fan ON |
| `0` | Fan OFF |

The firmware configures Bluetooth serial at 9600 baud.

## Required Libraries

- Adafruit GFX Library
- Adafruit ST7735 and ST7789 Library
- SoftwareSerial and SPI from the supported Arduino core

## How It Works

1. A mobile Bluetooth serial application sends `1` or `0`.
2. Arduino receives the character through SoftwareSerial.
3. The relay output changes according to the command.
4. The TFT display updates to show the fan state.

## Limitations

- The displayed “Bluetooth Connected” text is a fixed label; the supplied sketch does not verify connection status.
- The firmware implements ON/OFF control, not fan speed control.
- Confirm the actual TFT dimensions and module pin labels; display breakouts can vary.
- Never connect a fan directly to an Arduino GPIO. Use a properly rated relay and safely enclosed power circuit. Mains-voltage wiring must be handled by a qualified person.

## Project Author

Karuppasamy Azhagar — Second-Year B.E. Electronics and Communication Engineering Student.

## Source-Code Pin Mapping Reference

The pin tables above match the definitions in `Bluetooth_Smart_Fan.ino`: SoftwareSerial uses D2 (Arduino RX) and D6 (Arduino TX), relay output is D8, and the ST7735 display uses CS D5, DC D4, RESET D3, MOSI D11 and SCK D13. The display's VCC, backlight and relay supply must follow the exact module ratings.

## Circuit Diagram

![Bluetooth smart fan circuit diagram](CIRCUIT%20DIAGRAM%20(2).png)

[Open circuit diagram](CIRCUIT%20DIAGRAM%20(2).png)

## Real-Time Working Images

![Bluetooth smart fan real-time working image 1](REAL%20TIME%20IMAGES%20(2).jpeg)

![Bluetooth smart fan real-time working image 2](REAL%20TIME%20IMAGES%20(3).jpeg)


