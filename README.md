# Debate Generator

*A pocket-sized device designed to spark meaningful conversations.*

![Debate Generator](assets/overview.jpg)

## Overview

Debate Generator is a standalone, bilingual embedded device built around an ESP32-S3 and a 3.49-inch touchscreen.

Originally designed as a handmade Christmas gift, it generates thought-provoking questions across 12 categories, ranging from philosophy and ethics to science, politics and human relationships.

The device operates entirely offline and combines a custom graphical interface, a rechargeable battery and a question selection algorithm designed to minimize repetitions.

## Features

- 194 curated debate questions
- 12 thematic categories
- English and French language support
- Instant language switching without changing the current question
- Philosophical and literary references for selected questions
- Shared question history across categories
- Automatic history reset when a category is exhausted
- Immediate repetition prevention when alternatives are available
- Battery level indicator
- Physical power button with long-press shutdown
- Fully offline operation

## Gallery

| Question display | Category selection |
| :---: | :---: |
| ![Question display](assets/question.jpg) | ![Category selection](assets/categories.jpg) |

## Question Categories

| | |
| --- | --- |
| Philosophy | Ethics |
| Society | Economics |
| Politics | Science & Technology |
| Environment | Relationships |
| Art & Culture | Psychology |
| Geopolitics | Dilemmas |

An additional **All** option allows questions to be generated from every category.

## Hardware

| Component | Specification |
| --- | --- |
| Development board | Waveshare ESP32-S3-Touch-LCD-3.49 V2 |
| Microcontroller | ESP32-S3 |
| Display | 3.49-inch touchscreen |
| Resolution | 640 × 172 pixels (landscape) |
| Flash memory | 16 MB |
| PSRAM | 8 MB |
| Battery | 3.7 V, 2000 mAh LiPo |
| Charging | USB-C |
| Enclosure | Waveshare protective case |

## Software Stack

| Technology | Purpose |
| --- | --- |
| C++ | Application logic and embedded firmware |
| Arduino | Embedded development framework |
| LVGL 9 | Graphical user interface |
| FreeRTOS | Task management |
| Python | Initial CLI prototype and data generation |
| JSON | Bilingual question database |
| Arduino CLI | Firmware compilation and upload |

## Software Architecture

The application separates question selection, graphical presentation, battery management and hardware initialization.

```text
JSON database
     |
     v
Python data generator
     |
     v
questions_data.h
     |
     v
Debate Engine <--> LVGL User Interface
                         |
                         v
                  Hardware Drivers

Battery Module --------> Battery Indicator

Arduino Entry Point ---> System Initialization
                    ---> Power Button Management
```

### Question Engine

The question engine maintains a shared history of previously generated questions across all categories.

When a category is exhausted, its history is reset automatically. The engine also tracks the last generated question for each category to minimize immediate repetitions.

Question history is stored in memory and resets when the device is restarted.

### Data Generation

Questions and translations are maintained in JSON files independently of the firmware.

A Python script converts these files into a C++ header containing static question and category arrays. This approach avoids runtime JSON parsing and external storage dependencies on the microcontroller.

### User Interface

The graphical interface is built with LVGL and includes custom fonts supporting French accents and special characters.

The interface is event-driven and runs within a dedicated FreeRTOS task, independently of the Arduino main loop.

### Battery Management

Battery voltage is measured through the ESP32-S3 ADC. Multiple samples are averaged to reduce measurement noise.

The battery percentage is estimated using linear voltage interpolation and refreshed every 30 seconds.

This method provides an approximate charge level rather than a precise state-of-charge measurement.

## Project Structure

```text
debate-generator/
├── assets/
├── data/
│   ├── questions.json
│   └── translations.json
├── experiments/
│   └── micropython/
├── licenses/
├── scripts/
│   └── generate_data.py
├── src/
│   ├── arduino/
│   │   └── DebateGenerator/
│   │       ├── DebateGenerator.ino
│   │       ├── battery.cpp
│   │       ├── battery.h
│   │       ├── debate_engine.cpp
│   │       ├── debate_engine.h
│   │       ├── debate_ui.cpp
│   │       ├── debate_ui.h
│   │       ├── questions_data.h
│   │       └── ...
│   └── cli.py
├── LICENSE
└── README.md
```

## Build and Installation

### Requirements

- Arduino CLI
- Arduino ESP32 core 3.3.0
- LVGL 9
- SensorLib
- Python 3

The board-specific libraries and LVGL configuration are available from the official [Waveshare repository](https://github.com/waveshareteam/ESP32-S3-Touch-LCD-3.49-V2).

The LVGL configuration must enable the Montserrat 14 font for the battery indicator.

### Generate Question Data

After modifying the JSON database, regenerate the C++ header:

```bash
python3 scripts/generate_data.py
```

### Compile the Firmware

```bash
arduino-cli compile \
  --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashMode=qio,FlashSize=16M,PartitionScheme=app3M_fat9M_16MB,PSRAM=opi,USBMode=hwcdc \
  src/arduino/DebateGenerator
```

### Upload the Firmware

Connect the device via USB-C and run:

```bash
arduino-cli upload \
  -p /dev/ttyACM0 \
  --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashMode=qio,FlashSize=16M,PartitionScheme=app3M_fat9M_16MB,PSRAM=opi,USBMode=hwcdc \
  src/arduino/DebateGenerator
```

Adjust the serial port according to your operating system and device configuration.

## Development Journey

The project was developed through three main stages:

1. **Python CLI prototype** — implementation of the question selection algorithm, bilingual data structure and repetition management.
2. **MicroPython experimentation** — exploration of hardware communication, touchscreen drivers and LVGL integration.
3. **Arduino and C++ implementation** — migration to the manufacturer's supported hardware framework, followed by graphical interface development, battery monitoring and power management.

The original Python prototype and MicroPython experiments are preserved in this repository as part of the development process.

## License and Credits

Original project contributions are publicly available for personal, educational and portfolio purposes. Commercial use and redistribution require prior written permission.

See [LICENSE](LICENSE) for the full terms.

Third-party components remain subject to their respective licenses:

- **Waveshare** — board support code and hardware examples, Apache 2.0.
- **Espressif Systems** — display, touchscreen and I/O expander drivers, Apache 2.0.
- **DejaVu Fonts** — custom font assets, Bitstream Vera license.
- **LVGL** — graphical user interface library, MIT license.

Third-party license notices for bundled components are available in the [licenses](licenses/) directory.

## Author

Designed and developed by Lisa Labatut.

December 2026.