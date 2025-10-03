#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
String TABLE = "ABCDEFGHIJKLMNOPQRSTUVWXYZ-'./()";
String CURRENT = "";
int binary = 0;

int waitForBit() {
  while (digitalRead(12) == LOW);
  
  delay(20);  
  int bit = digitalRead(13);
  delay(20);
  while (digitalRead(12) == HIGH);
  
  return bit;
}

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);

  pinMode(13, INPUT);
  pinMode(12, INPUT);
}

void loop() {
  // wait for 5 bits to form a character
  String bin = "";
  while (bin.length() < 5) {
    char c = waitForBit() + '0';               // get next bit
    bin += c;
    binary += (c - '0') * (1 << (bin.length() - 1)); // LSB first

    lcd.cursor();
    lcd.setCursor(0, 1);
    lcd.print(bin);
  }

  if (binary >= 0 && binary < TABLE.length()) {
    CURRENT += TABLE[binary];
  }

  // update LCD row 0 and clear row 1
  lcd.setCursor(0, 0);
  lcd.print(CURRENT);
  
  bin = "";
  binary = 0;
  lcd.setCursor(0, 1);
  lcd.print("     "); // clear row 1
}

