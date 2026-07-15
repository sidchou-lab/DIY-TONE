/*
  created by Sid for steAm
  Arduino Nano Tone DIY instrument
  D2-D12 : Buttons (external pull-down resistors)
  D13    : Speaker output
*/

const byte speakerPin = 13;

//// ---- 11 buttons ---- ////
// Button pins (11 buttons)
const byte buttonPins[] = {
  2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12
};

// Japanese Yo Scale (C)
const int notes[] = {
  262,  // C4
  294,  // D4
  349,  // F4
  392,  // G4
  440,  // A4
  523,  // C5
  587,  // D5
  698,  // F5
  784,  // G5
  880,  // A5

  1047  // C6
};

/*
//// ---- 11 buttons ---- ////
const byte buttonPins[] = { 2, 3, 4, 5, 6 };
const int notes[] = {
  262,  // C4
  294,  // D4
  349,  // F4
  392,  // G4
  440,  // A4
};
*/

const byte numButtons = sizeof(buttonPins);
// track button press sequance
byte buttonStack[numButtons] = { 0 };

//// ---- Debounce ---- ////
const unsigned long debounceDelay = 20;  // milliseconds

bool stableState[numButtons] = { false };
bool lastReading[numButtons] = { false };
unsigned long lastDebounceTime[numButtons] = { 0 };

//// ---- Main Code ---- ////

void setup() {
  for (byte i = 0; i < numButtons; i++) {
    pinMode(buttonPins[i], INPUT);  // External pull-down resistor
  }
  pinMode(speakerPin, OUTPUT);
}

void loop() {

  for (byte i = 0; i < numButtons; i++) {

    // Debounce
    bool reading = digitalRead(buttonPins[i]);

    // Input changed? Start debounce timer.
    if (reading != lastReading[i]) {
      lastDebounceTime[i] = millis();
      lastReading[i] = reading;
    }
    // Has it been stable long enough?
    unsigned long now = millis();
    if ((now - lastDebounceTime[i]) > debounceDelay) {

      // Has the stable state actually changed?
      if (reading != stableState[i]) {
        stableState[i] = reading;
        // state changed

        if (stableState[i]) {
          if (!isInStack(buttonPins[i])) {
            addToStack(buttonPins[i]);
          }  
          // add to stack

        } else {
          // pins low
          removeFromStack(buttonPins[i]);
          // if in stack > remove
        }
      }
    }
  }

  // play note
  if (buttonStack[0] == 0) {
    noTone(speakerPin);
  } else {
    tone(speakerPin, notes[buttonStack[0] - 2]);
  }
}

bool isInStack(byte num) {
  for (byte i = 0; i < numButtons; i++) {
    if (buttonStack[i] == num) {
      return true;
    }
    if (buttonStack[i] == 0) {
      return false;
    }
  }
  return false;
}
void addToStack(byte num) {
  for (byte i = numButtons - 1; i > 0; i--) {
    buttonStack[i] = buttonStack[i - 1];
  }
  buttonStack[0] = num;
}
void removeFromStack(byte num) {
  byte pos = 255;

  // Find the button
  for (byte i = 0; i < numButtons; i++) {
    if (buttonStack[i] == num) {
      pos = i;
      break;
    }
  }

  // Not found
  if (pos == 255)
    return;

  // Shift everything left
  for (byte i = pos; i < numButtons - 1; i++) {
    buttonStack[i] = buttonStack[i + 1];
    if (buttonStack[i + 1] == 0) { break; }
  }

  // Empty last slot
  buttonStack[numButtons - 1] = 0;
}
