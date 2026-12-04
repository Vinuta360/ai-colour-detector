#include <LiquidCrystal.h>

#define S0 8
#define S1 9
#define S2 10
#define S3 11
#define OUT 12

LiquidCrystal lcd(2, 3, 4, 5, 6, 7); // RS, E, D4, D5, D6, D7

// Calibration: pulse width in microseconds for white and black.
// Change these after calibrating your sensor.
int rWhite = 30, rBlack = 200;
int gWhite = 30, gBlack = 200;
int bWhite = 30, bBlack = 200;

const char* names[] = {"Red", "Green", "Blue", "Yellow", "Orange",
                       "Purple", "Pink", "White", "Black"};
const int ref[][3] = {
  {255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 0}, {255, 128, 0},
  {128, 0, 128}, {255, 105, 180}, {255, 255, 255}, {0, 0, 0}
};

int readChannel(bool s2, bool s3, int whiteVal, int blackVal) {
  digitalWrite(S2, s2);
  digitalWrite(S3, s3);
  delay(50);
  int pulse = pulseIn(OUT, LOW);
  int value = map(pulse, whiteVal, blackVal, 255, 0);
  return constrain(value, 0, 255);
}

const char* closestColour(int r, int g, int b) {
  long best = 999999L;
  int idx = 0;
  for (int i = 0; i < 9; i++) {
    long dr = r - ref[i][0];
    long dg = g - ref[i][1];
    long db = b - ref[i][2];
    long d = dr * dr + dg * dg + db * db;
    if (d < best) { best = d; idx = i; }
  }
  return names[idx];
}

void setup() {
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(OUT, INPUT);
  digitalWrite(S0, HIGH);   // 20% frequency scaling
  digitalWrite(S1, LOW);
  lcd.begin(16, 2);
  Serial.begin(9600);
  lcd.print("Colour Detector");
  delay(1500);
}

void loop() {
  int r = readChannel(LOW, LOW, rWhite, rBlack);
  int g = readChannel(HIGH, HIGH, gWhite, gBlack);
  int b = readChannel(LOW, HIGH, bWhite, bBlack);

  const char* name = closestColour(r, g, b);

  lcd.clear();
  lcd.print(name);
  lcd.setCursor(0, 1);
  lcd.print("R");
  lcd.print(r);
  lcd.print(" G");
  lcd.print(g);
  lcd.print(" B");
  lcd.print(b);

  Serial.print(name);
  Serial.print("  RGB: ");
  Serial.print(r);
  Serial.print(", ");
  Serial.print(g);
  Serial.print(", ");
  Serial.println(b);
  delay(500);
}
