#include <LiquidCrystal.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Buttons
#define B1 10
#define B2 A0
#define B3 A1
#define B4 A2

// 7447 input pins
#define A 6
#define B 7
#define C 8
#define D 9

int c1 = 0, c2 = 0, c3 = 0, c4 = 0;

void setup() {
  lcd.begin(16, 2);

  Serial.begin(9600);   // ✅ ADDED

  pinMode(B1, INPUT_PULLUP);
  pinMode(B2, INPUT_PULLUP);
  pinMode(B3, INPUT_PULLUP);
  pinMode(B4, INPUT_PULLUP);

  pinMode(A, OUTPUT);
  pinMode(B, OUTPUT);
  pinMode(C, OUTPUT);
  pinMode(D, OUTPUT);

  lcd.print("Voting Machine");
  delay(2000);
  lcd.clear();
}

void loop() {

  if (digitalRead(B1) == LOW) {
    c1++;
    showData("Candidate 1", c1);
    delay(300);
  }

  if (digitalRead(B2) == LOW) {
    c2++;
    showData("Candidate 2", c2);
    delay(300);
  }

  if (digitalRead(B3) == LOW) {
    c3++;
    showData("Candidate 3", c3);
    delay(300);
  }

  if (digitalRead(B4) == LOW) {
    c4++;
    showData("Candidate 4", c4);
    delay(300);
  }

  // ✅ ADDED SERIAL OUTPUT
  Serial.print("C1:");
  Serial.print(c1);
  Serial.print(",C2:");
  Serial.print(c2);
  Serial.print(",C3:");
  Serial.print(c3);
  Serial.print(",C4:");
  Serial.println(c4);
}

// Function to display on LCD + 7 segment
void showData(String name, int count) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(name);
  lcd.setCursor(0, 1);
  lcd.print("Votes: ");
  lcd.print(count);

  display7seg(count % 10);
}

// Send BCD to 7447
void display7seg(int num) {
  digitalWrite(A, num & 1);
  digitalWrite(B, (num >> 1) & 1);
  digitalWrite(C, (num >> 2) & 1);
  digitalWrite(D, (num >> 3) & 1);
}