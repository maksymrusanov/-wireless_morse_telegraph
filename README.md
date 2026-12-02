# ESP32 Morse Code Telegraph

An ESP32-based Morse code telegraph developed in C++ using the Arduino framework and PlatformIO.

The system converts physical button presses into Morse code symbols, decodes them into readable text in real time, and provides visual and audible feedback through an LED and a buzzer.

This project explores embedded programming, signal timing, hardware interfaces, and the fundamentals of digital communication.

## Features

- Real-time Morse code encoding and decoding
- Physical button input
- Visual and audible feedback
- Automatic dot and dash recognition
- Software button debouncing
- Automatic letter and word separation
- Automatic message completion and buffer clearing
- Non-blocking manual input using `millis()`
- Support for English letters (A–Z) and numbers (0–9)
- Automated demonstration mode
- Real-time Serial Monitor output

## Hardware Requirements

| Component | Quantity |
|---|---:|
| ESP32-WROOM-32 | 1 |
| Push button | 1 |
| LED | 1 |
| Active buzzer | 1 |
| 330 Ω resistor | 1 |
| Breadboard | 1 |
| Jumper wires | Several |

## Pin Configuration

| Component | ESP32 GPIO | Mode |
|---|---|---|
| Push button | GPIO 27 | INPUT_PULLUP |
| Buzzer | GPIO 26 | OUTPUT |
| LED | GPIO 13 | OUTPUT |

### Wiring

```text
GPIO 27 ─── Push Button ─── GND

GPIO 13 ─── 330Ω ─── LED ─── GND

GPIO 26 ─── Buzzer ─── GND
```

The push button uses the ESP32's internal pull-up resistor, eliminating the need for an external resistor.

The LED requires a current-limiting resistor. If the buzzer exceeds the GPIO current rating, use a suitable transistor driver.

## System Architecture

```text
Physical Button
      |
      v
Button Debouncing
      |
      v
Press Duration Measurement
      |
      v
Dot / Dash Recognition
      |
      v
Morse Code Buffer
      |
      v
Morse Code Decoder
      |
      v
Decoded Message
      |
      v
Serial Monitor
```

## How It Works

The ESP32 continuously monitors the button state and measures the duration of each press.

- A short press represents a dot (`.`).
- A long press represents a dash (`-`).
- A short pause separates symbols within a letter.
- A longer pause completes and decodes a letter.
- A word gap inserts a space.
- An extended pause completes the message and clears the buffer.

The LED and buzzer are activated while the button is pressed, providing immediate feedback.

Morse code sequences are stored in a `std::map<String, char>` and converted into their corresponding alphanumeric characters.

## Timing Configuration

| Parameter | Duration |
|---|---:|
| Standard dot | 200 ms |
| Standard dash | 600 ms |
| Dot/dash threshold | 400 ms |
| Letter gap | 600 ms |
| Word gap | 1400 ms |
| Message timeout | 3000 ms |
| Button debounce | 20 ms |

Timing parameters can be modified directly in the source code.

```cpp
constexpr unsigned long DOT_DURATION = 200;
constexpr unsigned long DASH_DURATION = DOT_DURATION * 3;
constexpr unsigned long SYMBOL_THRESHOLD = DOT_DURATION * 2;
constexpr unsigned long LETTER_GAP = DOT_DURATION * 3;
constexpr unsigned long WORD_GAP = DOT_DURATION * 7;
constexpr unsigned long MESSAGE_GAP = 3000;
constexpr unsigned long DEBOUNCE_DELAY = 20;
```

## Example

Morse code input:

```text
.... . .-.. .-.. --- / --. .. - .... ..- -...
```

Decoded message:

```text
HELLO GITHUB
```

### Example Serial Monitor Output

```text
Morse Telegraph Ready
Short press: DOT
Long press: DASH
--------------------

Duration: 183 ms
Morse: .
Duration: 217 ms
Morse: ..
Duration: 192 ms
Morse: ...
Duration: 245 ms
Morse: ....

Decoded letter: H
Message: H

Duration: 178 ms
Morse: .

Decoded letter: E
Message: HE

...

Decoded letter: O
Message: HELLO

Word completed

...

Decoded letter: B
Message: HELLO GITHUB

Word completed
Final message: HELLO GITHUB
Message cleared
```

## Demonstration Mode

The project includes an automated demonstration function that simulates manual Morse code input using randomized press durations.

```cpp
simulateMorse(
    ".... . .-.. .-.. --- / --. .. - .... ..- -..."
);
```

The demonstration activates the LED and buzzer, generates Morse code symbols, and displays the decoded message in the Serial Monitor.

Unlike manual input, the demonstration mode currently uses blocking delays.

## Project Structure

```text
esp32_morse_telegraph/
├── include/
├── lib/
├── src/
│   └── main.cpp
├── test/
├── .gitignore
├── platformio.ini
└── README.md
```

## Getting Started

### Requirements

- PlatformIO Core
- ESP32 development board
- USB data cable
- Arduino framework

### PlatformIO Configuration

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200
```

### Build

```bash
pio run
```

### Upload

```bash
pio run --target upload
```

### Serial Monitor

```bash
pio device monitor --baud 115200
```

### Clean Build Files

```bash
pio run --target clean
```

## Technologies

- C++
- ESP32
- Arduino Framework
- PlatformIO
- GPIO
- STL Containers
- Embedded Systems
- Software Debouncing
- Non-blocking Timing
- Digital Communication
- Morse Code

## Development Roadmap

### Phase 1 — Local Morse Code Telegraph

- [x] Physical button input
- [x] LED and buzzer feedback
- [x] Dot and dash recognition
- [x] Morse code decoding
- [x] Automatic letter separation
- [x] Automatic word separation
- [x] Automatic message completion
- [x] Serial Monitor output
- [x] Automated demonstration mode

### Phase 2 — Wireless Morse Code Telegraph

- [ ] NRF24L
