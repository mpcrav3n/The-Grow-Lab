//#include <SD.h>
//#include <SPI.h>
#include <DHT.h>
#include <Servo.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2); 
#define DHTPIN 2     // what pin we're connected to
#define DHTTYPE DHT22  


float hum;  
float temp; 
float right_calibrated;
float left_calibrated;
int value;
float soilmoistureLeft;
float soilmoistureRight;
int servo1 = 3;
int servo2 = 5;
int time1 = 0;
int counter = 0;
int SDA_test = A4;
int SCL_test = A5;
int fan = 4;
Servo servoLeft;
Servo servoRight;


DHT dht(DHTPIN, DHTTYPE);



void setup() {
  // Open serial communications and wait for port to open:
  Serial.begin(9600);
  Serial.print("test");
  dht.begin(); 
  pinMode(A0, INPUT);
  pinMode(A1, INPUT);
  pinMode(fan, OUTPUT);
  lcd.begin(16, 2);
  //lcd.init();         // Initialize the LCD
  lcd.backlight();    // Turn on the backlight
  

  servoLeft.attach(3);
  servoRight.attach(5);
   
}


void loop() {

// Read Values
  hum = dht.readHumidity();
  temp= dht.readTemperature();
  time1 = counter ;
  soilmoistureLeft = analogRead(A0);
  soilmoistureRight = analogRead(A1);



  // Sensor 1 (Left):  moisture = 98.5 - (0.228 * raw),  R²=0.97
  left_calibrated  = 98.5 - (0.228 * soilmoistureLeft);

  // Sensor 2 (Right): moisture = 95.8 - (0.222 * raw),  R²=0.97
  right_calibrated = 95.8 - (0.222 * soilmoistureRight);

  // Clamp both to 0-100% *** UPDATED - added clamping ***
  if (left_calibrated  > 100) left_calibrated  = 100;
  if (left_calibrated  < 0)   left_calibrated  = 0;
  if (right_calibrated > 100) right_calibrated = 100;
  if (right_calibrated < 0)   right_calibrated = 0;


// Servo Pinch Valves
if (soilmoistureLeft < 500) {
  servoLeft.write(90);   // close (dry)
} else {
  servoLeft.write(0);  // open (wet)
}

if (soilmoistureRight < 500) {
  servoRight.write(0);   // close (dry)
} else {
  servoRight.write(90);  // open (wet)
}


// Fan Regulation

if ((temp > 27) || (hum > 87)) {
  if (temp > 16) {
    digitalWrite(fan, HIGH);
  } else {
    digitalWrite(fan, LOW);
  }
} else {
  digitalWrite(fan, LOW);
}


// LCD and Serial print 



  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temp);
  lcd.print((char)223);
  lcd.setCursor(8, 0);
  lcd.print("H:");
  lcd.print(hum);

  lcd.setCursor(0, 1);
  lcd.print("S1:");
  lcd.print(left_calibrated);
  lcd.print("%");

  lcd.setCursor(8, 1);
  lcd.print("S2:");
  lcd.print(right_calibrated);
  lcd.print("%");

  counter = counter + 1;
  delay(1500);










  Serial.print(time1);
  Serial.print(",");
  Serial.print(soilmoistureLeft);
  Serial.print(",");
  Serial.print(soilmoistureRight);
  Serial.print(",");
  Serial.print(hum);
  Serial.print(",");
  Serial.print(temp);
  Serial.print(",");
  Serial.print(left_calibrated);
  Serial.print(",");
  Serial.print(right_calibrated);
  Serial.print("\n");
}
