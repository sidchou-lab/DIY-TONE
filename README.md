# Arduino Nano DIY Instrument
 

A simple monophonic musical instrument for the Arduino Nano using push buttons and the built-in `tone()` library.

Each button plays a note from a Japanese pentatonic scale. The instrument prioritizes the **last button pressed**, allowing expressive playing similar to a keyboard.

---

## Features

- Arduino Nano compatible
- Uses the built-in `tone()` library
- Last-key priority (latest pressed note plays)
- Automatically returns to the previous note when the latest key is released
- Easily customizable scales and notes
- Software debouncing for reliable button input

## Hardware
#### Components

- Arduino Nano
- 11 × Push buttons
- 11 × 10 kΩ resistors (external pull-down resistors)
- Piezo speaker or small passive buzzer
- Optional 100 Ω variable resistor in series with the speaker
- Breadboard and jumper wires

---
## Wiring
example with arduino uno

![alt text](<instrument _circuit.png>)
---

## License

MIT License

---

Created by **Sid** for **steAm**