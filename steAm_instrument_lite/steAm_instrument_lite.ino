/*
  created by Sid for steAm
  Arduino Nano Tone DIY instrument (Lite)
  D2-D12 : Buttons (external pull-down resistors)
  D13    : Speaker output
  > most left button pressed is played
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

//// ---- Main Code ---- ////

void setup() {
  for (byte i = 0; i < numButtons; i++) {
    pinMode(buttonPins[i], INPUT);  // External pull-down resistor
  }
  pinMode(speakerPin, OUTPUT);
}

void loop()
{
  bool notePlaying = false;

  for (byte i = 0; i < numButtons; i++)
  {
    if (digitalRead(buttonPins[i]) == HIGH)
    {
      tone(speakerPin, notes[i]);
      notePlaying = true;
      break; // Play the first pressed button only
    }
  }

  if (!notePlaying)
  {
    noTone(speakerPin);
  }
}