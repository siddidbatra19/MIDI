#include <Arduino.h>
#include "USB.h"
#include "USBMIDI.h"
#include <Adafruit_NeoPixel.h>

SET_USB_MIDI_DEVICE_NAME("MIDI Keypad");
USBMIDI MIDI;

const int touchPins[7] = {13, 12, 11, 10, 9, 8, 7};
const int midiNotes[7] = {60, 62, 64, 65, 67, 69, 71};

bool keyPressed[7] = {false};
uint16_t baseline[7];
const int threshold = 15;
const int switchPins[3] = {4, 5, 6};
const int switchNotes[3] = {72, 73, 74};

bool switchPressed[3] = {false};
bool switchLastReading[3] = {HIGH};
unsigned long switchDebounceTime[3] = {0};

const unsigned long debounceDelay = 25;

const int encoderA = 43;  
const int encoderB = 44;  
int encoderState = 0;
int encoderPosition = 0;
int encoderValue = 64;
const int encoderCC = 16;

const int8_t encoderTable[16] = {
   0, -1,  1,  0,
   1,  0,  0, -1,
  -1,  0,  0,  1,
   0,  1, -1,  0
};
const int sliderPins[2] = {1, 2};
const int sliderCC[2] = {17, 18};
int lastSliderValue[2] = {-1, -1};

#define LED_PIN 3
#define LED_COUNT 3

Adafruit_NeoPixel pixels(
  LED_COUNT,
  LED_PIN,
  NEO_GRB + NEO_KHZ800
);

void noteOn(int note) {
  MIDI.write(0x90);
  MIDI.write(note);
  MIDI.write(100);
}
void noteOff(int note) {
  MIDI.write(0x80);
  MIDI.write(note);
  MIDI.write(0);
}
void controlChange(int controller, int value) {
  MIDI.write(0xB0);
  MIDI.write(controller);
  MIDI.write(constrain(value, 0, 127));
}
void initializeTouchPads() {
  for (int i = 0; i < 7; i++) {
    uint32_t total = 0;
    for (int j = 0; j < 30; j++) {
      total += touchRead(touchPins[i]);
      delay(10);
    }
    baseline[i] = total / 30;
  }
}
void readTouchPads() {

  for (int i = 0; i < 7; i++) {
    uint16_t value = touchRead(touchPins[i]);
    bool touched =
      value > baseline[i] + threshold;
    if (touched && !keyPressed[i]) {
      noteOn(midiNotes[i]);
      keyPressed[i] = true;
    }
    if (!touched && keyPressed[i]) {
      noteOff(midiNotes[i]);
      keyPressed[i] = false;
    }
    if (!keyPressed[i]) {
      baseline[i] =
        (baseline[i] * 99 + value) / 100;
    }
  }
}
void readSwitches() {

  for (int i = 0; i < 3; i++) {
    bool reading = digitalRead(switchPins[i]);
    if (reading != switchLastReading[i]) {
      switchDebounceTime[i] = millis();
    }
    if (millis() - switchDebounceTime[i] > debounceDelay) {
      bool pressed = (reading == LOW);
      if (pressed && !switchPressed[i]) {
        noteOn(switchNotes[i]);
        switchPressed[i] = true;
      }
      if (!pressed && switchPressed[i]) {
        noteOff(switchNotes[i]);
        switchPressed[i] = false;
      }}
    switchLastReading[i] = reading;
  }}
void readEncoder() {
  int a = digitalRead(encoderA);
  int b = digitalRead(encoderB);
  int newState = (a << 1) | b;
  int transition =
    (encoderState << 2) | newState;
  encoderPosition += encoderTable[transition];
  encoderState = newState;

  if (encoderPosition >= 4) {
    encoderValue++;
    encoderPosition = 0;
    encoderValue = constrain(encoderValue, 0, 127);

    controlChange(encoderCC, encoderValue);
  }

  if (encoderPosition <= -4) {
    encoderValue--;
    encoderPosition = 0;
    encoderValue = constrain(encoderValue, 0, 127);

    controlChange(encoderCC, encoderValue);
  }
}
void readSliders() {
  for (int i = 0; i < 2; i++) {
    int rawValue = analogRead(sliderPins[i]);
    int midiValue = map(rawValue, 0, 4095, 0, 127);
    midiValue = constrain(midiValue, 0, 127);

    if (lastSliderValue[i] < 0 ||
        abs(midiValue - lastSliderValue[i]) >= 2) {
      controlChange(sliderCC[i], midiValue);
      lastSliderValue[i] = midiValue;
    }}}
void updateLEDs() {
  for (int led = 0; led < LED_COUNT; led++) {
    bool active = false;

    int startKey;
    int endKey;

    if (led == 0) {
      startKey = 0;
      endKey = 3;
    }
    else if (led == 1) {
      startKey = 3;
      endKey = 5;
    }
    else {
      startKey = 5;
      endKey = 7;
    }

    for (int i = startKey; i < endKey; i++) {
      if (keyPressed[i]) {
        active = true;
      }
    }

    if (switchPressed[led]) {
      pixels.setPixelColor(
        led,
        pixels.Color(255, 255, 255)
      );
    }
    else if (active) {
      pixels.setPixelColor(
        led,
        pixels.Color(0, 100, 255)
      );
    }
    else {

      pixels.setPixelColor(
        led,
        pixels.Color(0, 0, 0)
      );
    }}

  pixels.show();
}
void setup() {
  MIDI.begin();
  USB.begin();

  delay(1000);

  for (int i = 0; i < 3; i++) {
    pinMode(switchPins[i], INPUT_PULLUP);
    switchLastReading[i] = digitalRead(switchPins[i]);
  }
  pinMode(encoderA, INPUT_PULLUP);
  pinMode(encoderB, INPUT_PULLUP);
  encoderState =
    (digitalRead(encoderA) << 1) |
    digitalRead(encoderB);
  analogReadResolution(12);
  pixels.begin();
  pixels.setBrightness(40);
  pixels.clear();
  pixels.show();
  initializeTouchPads();
}
void loop() {
  readTouchPads();
  readSwitches();
  readEncoder();
  readSliders();
  updateLEDs();
  delay(5);
}