#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
String TABLE = "ABCDEFGHIJKLMNOPQRSTUVWXYZ-'./()";
String TEST = "HELLOWORLD";  // all uppercase to match TABLE

void setup() {
  lcd.init();
  lcd.backlight();
  // Serial.begin(9600);
  
  lcd.setCursor(0, 0);
  lcd.print(TEST); // show full sentence
  
  pinMode(13, OUTPUT);
  pinMode(12, OUTPUT);
  digitalWrite(12, LOW);
}

void showAndSend(char now) {
  int number = TABLE.indexOf(now);
  if (number < 0) number = 0; // fallback if char not in TABLE

  // clear row 1 before printing new bits
  lcd.setCursor(0, 1);
  lcd.print("     ");

  for (int i = 0; i < 5; i++) {        // LSB first
    int bit = (number >> i) & 1;
    lcd.setCursor(i, 1);
    lcd.print(bit);
    
    digitalWrite(13, bit ? HIGH : LOW);
    delay(20);
  	digitalWrite(12, HIGH);
    delay(20);
    digitalWrite(12, LOW);
  	delay(20);
  
    
    // if(digitalRead(13) == HIGH) digitalWrite(13, LOW);
  }
}

void loop() {
  lcd.setCursor(0, 0);
  lcd.print(TEST); // refresh first row

  for (int i = 0; i < TEST.length(); i++) {
    lcd.cursor();
    lcd.setCursor(i, 0);   // move cursor to current character
    
    char now = TEST[i];
    showAndSend(now);
  }
  delay(2000);             // wait before repeating
}

