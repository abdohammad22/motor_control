#include <LiquidCrystal.h> 
#include <Keypad.h> 
const byte ROWS = 4; 
const byte COLS = 4; 
// Define the Keymap
char keys[ROWS][COLS] = {
  {'7','8','9','/'},
  {'4','5','6','*'},
  {'1','2','3','-'},
  {'C','0','#','+'}
};
byte rowPins[ROWS] = { 0, 1, 2, 3 };
byte colPins[COLS] = { 4, 5, 6, 7 }; 
Keypad kpd = Keypad( makeKeymap(keys), rowPins, colPins, ROWS, COLS ); //  Create the Keypad
const int rs = A0, en = A1, d4 = A2, d5 = A3, d6 = A4, d7 = A5; //Pins to which LCD is connected
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
char key,DIRR;
int buzzer = 11, dir1 = 10, dir2 = 9,EN1 = 8,D=0;
float speedvalue = 0.0;
void setup() {
  lcd.begin(16,2);
  lcd.setCursor(0,0);
  lcd.print("DIR      speed");
  analogWrite(dir1,0);
  analogWrite(dir2,0);
  digitalWrite(EN1,1);
  
}

void loop() {
  key=kpd.getKey();
 if (key=='C')
 {
  D++;
  delay(500);
  analogWrite(dir1,speedvalue);
  analogWrite(dir2,0);
  lcd.setCursor(0,1);
  lcd.print("DIR 1");
  DIRR=10;
  if(D==2)
  {
  delay(500);
  analogWrite(dir2,speedvalue);
  analogWrite(dir1,0);
  D=0;
  lcd.setCursor(0,1);
  lcd.print("DIR 2");
  DIRR=9;
  }
 }
else if(key=='+')
{
  speedvalue=speedvalue+25.5;
   if(speedvalue>=255.0)
  {
    speedvalue=255;
   analogWrite(buzzer,255);
    
  }
  analogWrite(DIRR,speedvalue);
  lcd.setCursor(10,1);
  lcd.print(speedvalue/2.55);
   analogWrite(buzzer,0);
}
else if (key=='-')
{
  speedvalue-=25.5;
  if(speedvalue<=0.0)
  {
    speedvalue=0;
    analogWrite(buzzer,125);
    
  }
  analogWrite(buzzer,0);
  analogWrite(DIRR,speedvalue);

  lcd.setCursor(10,1);
  lcd.print(speedvalue/2.55);
 
}
}
