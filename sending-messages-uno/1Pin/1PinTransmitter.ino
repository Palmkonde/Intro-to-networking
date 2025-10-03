#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

const String TABLE = "ABCDEFGHIJKLMNOPQRSTUVWXYZ-' /()";
const String TEST = "HELLO WORLDZXCD";
const int BPS = 10;
const int DELAY = 1000 / BPS;

void setup() {
  lcd.init();
  lcd.backlight();
  
  lcd.setCursor(0, 0);
  lcd.print(TEST);
  
  pinMode(13, OUTPUT);
  digitalWrite(13, LOW);  // start with LOW
}

void showAndSend(char now) {
  int number = TABLE.indexOf(now);
  if (number < 0) number = 0;
  
  // clear row 1 before printing new bits
  lcd.noCursor();
  lcd.setCursor(0, 1);
  lcd.print("     ");
  
  for (int i = 0; i < 5; i++) {
    int bit = (number >> i) & 1;  // LSB first
    
    lcd.setCursor(i, 1);
    lcd.print(bit);
  
    // send start bit
    digitalWrite(13, HIGH);
    delay(DELAY);
    
    digitalWrite(13, bit);    
    delay(DELAY);
    // digitalWrite(13, LOW);
    // delay(DELAY_GEN);
    digitalWrite(13, LOW);
  	delay(DELAY);
  }
  
  
}

void loop() {
  lcd.setCursor(0, 0);
  lcd.print(TEST); 
  
  for (int i = 0; i < TEST.length(); i++) {
    lcd.cursor();
    lcd.setCursor(i, 0);
    
    char now = TEST[i];
    showAndSend(now);  
  }
  
  delay(2000);
}