#include <Bounce2.h>
#include "SevenSegmentDisplay.h"

#define MIDI_CHANNEL (char)0

// Instantiate button objects
Bounce2::Button button1 = Bounce2::Button();
Bounce2::Button button2 = Bounce2::Button();
Bounce2::Button button3 = Bounce2::Button();
Bounce2::Button button4 = Bounce2::Button();
Bounce2::Button button5 = Bounce2::Button();
Bounce2::Button button6 = Bounce2::Button();
Bounce2::Button buttonShift = Bounce2::Button();


// 6 buttons, 1 shift
// button layout:
//  _________
// | 4 5 6   |
// |_1_2_3_s_|


// pins
const int button1Pin = 25;
const int button2Pin = 32;
const int button3Pin = 33;
const int button4Pin = 34;
const int button5Pin = 39;
const int button6Pin = 36;
const int buttonShiftPin = 35;

// expression pedal jack input
const int expPin = 4;

byte lineToDisplay[] = {
  B01111110,  // A
  B01111101,  // B
  B01111011,  // C
  B01110111,  // D
  B01101111,  // E
  B01011111,  // F
  B00111111,  // G
};

// seven segment pins
// 18 19 21 22 23 27 26 17 
const int sevenArray[] = {19,17,27,26,18,21,22,23};
SevenSegmentDisplay screen(
  sevenArray[0],
  sevenArray[1],
  sevenArray[2],
  sevenArray[3],
  sevenArray[4],
  sevenArray[5],
  sevenArray[6],
  sevenArray[7],
  true);

bool areWeShifted = 0;
char currentPreset = '1';

// blink and time stuff
unsigned long currentMillis = 0;

unsigned long prevShiftBlinkMillis = 0;
const int blinkDuration = 300;
bool blinkState = 0;

const int spinDelay = 300;
unsigned long prevSpinMillis = 0;

const int spinHold = 69;
unsigned long prevHoldMillis = 0;

int currentChar = 0;

int expVal = 0;

void setup() {
  Serial.begin(115200);

  // attach bounce2 buttons
  button1.attach(button1Pin, INPUT);
  button1.setPressedState(LOW);

  button2.attach(button2Pin, INPUT);
  button2.setPressedState(LOW);
  
  button3.attach(button3Pin, INPUT);
  button3.setPressedState(LOW);
  
  button4.attach(button4Pin, INPUT);
  button4.setPressedState(LOW);
  
  button5.attach(button5Pin, INPUT);
  button5.setPressedState(LOW);
  
  button6.attach(button6Pin, INPUT);
  button6.setPressedState(LOW);
  
  buttonShift.attach(buttonShiftPin, INPUT);
  buttonShift.setPressedState(LOW);

  pinMode(expPin, INPUT);
}



void loop() {
  button1.update();
  button2.update();
  button3.update();
  button4.update();
  button5.update();
  button6.update();
  buttonShift.update();

  expVal = analogRead(expPin);

  currentMillis = millis();

  if (areWeShifted) {
    shiftBlinker();
    spin();
  } else {
      screen.displayDecimalPoint(false);
  }

  if(button1.pressed()) {
    if (areWeShifted){
      screen.displayCharacter(currentPreset);
      sendCC(MIDI_CHANNEL,108,127);
      areWeShifted = 0;
    } 
    else {
      screen.displayCharacter('1');
      currentPreset = '1';
      sendCC(MIDI_CHANNEL,102,127);
    }
  }

  if(button2.pressed()) {
    if (areWeShifted){
      screen.displayCharacter(currentPreset);
      sendCC(MIDI_CHANNEL,109,127);
      areWeShifted = 0;
    } 
    else {
      screen.displayCharacter('2');
      currentPreset = '2';
      sendCC(MIDI_CHANNEL,103,127);
    }
  }

  if(button3.pressed()) {
    if (areWeShifted){
      screen.displayCharacter(currentPreset);
      sendCC(MIDI_CHANNEL,110,127);
      areWeShifted = 0;
    } 
    else {
      screen.displayCharacter('3');
      currentPreset = '3';
      sendCC(MIDI_CHANNEL,104,127);
    }
  }

  if(button4.pressed()) {
    if (areWeShifted){
      screen.displayCharacter(currentPreset);
      sendCC(MIDI_CHANNEL,111,127);
      areWeShifted = 0;
    } 
    else {
      screen.displayCharacter('4');
      currentPreset = '4';
      sendCC(MIDI_CHANNEL,105,127);
    }
  }

  if(button5.pressed()) {
    if (areWeShifted){
      screen.displayCharacter(currentPreset);
      sendCC(MIDI_CHANNEL,112,127);
      areWeShifted = 0;
    } 
    else {
      screen.displayCharacter('5');
      currentPreset = '5';
      sendCC(MIDI_CHANNEL,106,127);
    }
  }

  if(button6.pressed()) {
    if (areWeShifted){
      screen.displayCharacter(currentPreset);
      sendCC(MIDI_CHANNEL,113,127);
      areWeShifted = 0;
    } 
    else {
      screen.displayCharacter('6');
      currentPreset = '6';
      sendCC(MIDI_CHANNEL,107,127);
    }
  }

  if(buttonShift.pressed()) {
    if (areWeShifted){
      screen.displayCharacter(currentPreset);
      areWeShifted = 0;
    }
    else {
      areWeShifted = 1;
    }
  }
}

void shiftBlinker(){
  if (currentMillis - prevShiftBlinkMillis >= blinkDuration) {
    prevShiftBlinkMillis = currentMillis;
    if(blinkState) {
      screen.displayDecimalPoint(true);
      blinkState = 0;
    }
    else {
      screen.displayDecimalPoint(false);
      blinkState = 1;
    }
  }
}

void spin() {
  if (currentMillis - prevHoldMillis >= spinHold){
    prevHoldMillis = currentMillis;
    bool bitToWrite;
    if (currentMillis - prevSpinMillis >= spinDelay) {
      currentChar = (currentChar+1)%6;
    }
    for (int s = 0; s < 7; s++) {
      bitToWrite = bitRead(lineToDisplay[currentChar], s);
      digitalWrite(sevenArray[s], bitToWrite);
    }
  }
}

// ===========util functions==============

// midi cc 102-119 free
// buttons 1-6 -> 102-107
// shifted 1-6 -> 108-113

//  plays a MIDI note
void noteSend(char cmd, char data1, char data2, int midiChannel) {
  cmd = cmd | char(midiChannel);  // merge channel number
  Serial.write(cmd);
  Serial.write(data1);
  Serial.write(data2);
}

void sendCC(byte channel, byte number, byte value) {
  Serial.write( 0xB0 | channel);
  Serial.write(number);  // controller number to use
  Serial.write(value);  // value to set controller
}

// sends voice change message
void voiceChange(int i){
    Serial.write(0xC0); // program change message
    Serial.write(i); 
}
