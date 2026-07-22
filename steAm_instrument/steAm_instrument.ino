/*
  created by Sid for steAm
  Arduino Nano Tone DIY instrument
  D2-D12 : Buttons (external pull-down resistors)
  D13    : Speaker output
  > last button pressed is played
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
//// ---- 5 buttons ---- ////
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
// Stack storing pressed buttons (most recent at index 0)
byte pinStack[numButtons];
const byte EMPTY = 255;

byte currentNote = EMPTY;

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
  for (byte i = 0; i < numButtons; i++) {
    pinStack[i] = EMPTY;  // init pinStacks to 255 (unselected)
  }
}

void loop() {

  unsigned long now = millis();

  for (byte i = 0; i < numButtons; i++) {

    // Debounce
    bool reading = digitalRead(buttonPins[i]);

    // Input changed? Start debounce timer.
    if (reading != lastReading[i]) {
      lastDebounceTime[i] = now;
      lastReading[i] = reading;
    }
    // Has it been stable long enough?
    if ((now - lastDebounceTime[i]) > debounceDelay) {

      // Has the stable state actually changed?
      if (reading != stableState[i]) {
        stableState[i] = reading;
        // state changed

        if (stableState[i]) {
          if (!isInStack(i)) {
            addToStack(i);
          }
          // add to stack

        } else {
          // pins low
          removeFromStack(i);
          // if in stack > remove
        }
      }
    }
  }

  // play note
  if (pinStack[0] == EMPTY) {
    currentNote = EMPTY;
    noTone(speakerPin);
  } else {
    if (pinStack[0] != currentNote) {
      currentNote = pinStack[0];
      tone(speakerPin, notes[currentNote]);
    }
  }
}

bool isInStack(byte num) {
  for (byte i = 0; i < numButtons; i++) {
    if (pinStack[i] == num) {
      return true;
    }
    if (pinStack[i] == EMPTY) {
      return false;
    }
  }
  return false;
}
void addToStack(byte num) {
  for (byte i = numButtons - 1; i > 0; i--) {
    pinStack[i] = pinStack[i - 1];
  }
  pinStack[0] = num;
}
void removeFromStack(byte num) {
  byte pos = EMPTY;

  // Find the button
  for (byte i = 0; i < numButtons; i++) {
    if (pinStack[i] == num) {
      pos = i;
      break;
    }
  }

  // Not found
  if (pos == EMPTY)
    return;

  // Shift everything left
  for (byte i = pos; i < numButtons - 1; i++) {
    pinStack[i] = pinStack[i + 1];
    if (pinStack[i + 1] == EMPTY) { break; }
  }

  // Empty last slot
  pinStack[numButtons - 1] = EMPTY;
}
