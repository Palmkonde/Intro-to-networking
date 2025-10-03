#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

const String TABLE = "ABCDEFGHIJKLMNOPQRSTUVWXYZ-' /()";
const int BPS = 10;
const int DELAY = 1000 / BPS;

String CURRENT = "";
String bin = "";
int binary = 0;
int lastState = LOW;

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print(CURRENT);
  
  pinMode(13, INPUT);
}

void reset_row1() {
  bin = "";
  binary = 0;
  lcd.setCursor(0, 1);
  lcd.print("     ");
}

int ReadBit() {
 	while(digitalRead(13) == LOW);
 	delay(DELAY * 1.5);
	
  	int bit;
  	bit = digitalRead(13);
   	while(digitalRead(13) == HIGH);

 	
  
  return bit;
}

void loop() {
  lcd.setCursor(0, 0);
  lcd.print(CURRENT);

    int bit = ReadBit();
    
    if(bin.length() < 5) {
      binary |= bit * (1 << (bin.length()));
      bin += (char)(bit + '0');
    }

    if(bin.length() == 5) {
      CURRENT += TABLE[binary];
      reset_row1();
    }
	
    lcd.setCursor(0, 1);
    lcd.print(bin);
}