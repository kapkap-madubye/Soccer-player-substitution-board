#include "LedControl.h"
#include <Keypad.h>

// MAX7219 Pins: DataIn=12, CLK=11, LOAD=10
// 2 devices: device 0 = OUT (red), device 1 = IN (green)
LedControl lc = LedControl(12, 11, 10, 2);

// Keypad setup
const byte ROWS = 4; 
const byte COLS = 3; 
char keys[ROWS][COLS] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'#','0','*'}
};
byte rowPins[ROWS] = {5, 4, 3, 2}; 
byte colPins[COLS] = {8, 7, 6}; 

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

int digitsEntered = 0;
int playerOut = -1;
int playerIn = -1;

void setup() {
  Serial.begin(9600);

  // Setup both MAX7219 displays
  for (int i = 0; i < 2; i++) {
    lc.shutdown(i, false);    
    lc.setIntensity(i, 8);    
    lc.clearDisplay(i);       
  }
}

void displayNumbers(int outNum, int inNum) {
  // Clear both displays
  lc.clearDisplay(0);
  lc.clearDisplay(1);

  // Player OUT (RED, device 0, digits 3 & 2)
  if (outNum >= 0) {
    int tens = outNum / 10;
    int ones = outNum % 10;
    if (outNum >= 10) lc.setDigit(0, 3, tens, false);
    lc.setDigit(0, 2, ones, false);
  }

  // Player IN (GREEN, device 1, digits 1 & 0)
  if (inNum >= 0) {
    int tens = inNum / 10;
    int ones = inNum % 10;
    if (inNum >= 10) lc.setDigit(1, 1, tens, false);
    lc.setDigit(1, 0, ones, false);
  }
}

void loop() {
  char key = keypad.getKey();
  
  if (key != NO_KEY) {
    Serial.print("Key pressed: ");
    Serial.println(key);

    if (key >= '0' && key <= '9') {
      int num = key - '0';

      if (digitsEntered < 2) {  
        if (playerOut == -1) playerOut = 0;
        playerOut = playerOut * 10 + num;
      } else {  
        if (playerIn == -1) playerIn = 0;
        playerIn = playerIn * 10 + num;
      }

      digitsEntered++;
      displayNumbers(playerOut, playerIn);
    }

    // Reset with '*'
    if (key == '*') {
      playerOut = -1;
      playerIn = -1;
      digitsEntered = 0;
      lc.clearDisplay(0);
      lc.clearDisplay(1);
      Serial.println("Reset");
    }

    // Confirm substitution with '#'
    if (key == '#') {
      Serial.print("Substitution: OUT ");
      Serial.print(playerOut);
      Serial.print(" (RED)   IN ");
      Serial.print(playerIn);
      Serial.println(" (GREEN)");

      playerOut = -1;
      playerIn = -1;
      digitsEntered = 0;
    }
  }
}

