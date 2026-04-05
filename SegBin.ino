#include <Wire.h>                      
#include <LiquidCrystal_I2C.h>        // library of I2C LCD
#include <Servo.h>                    // library of Servo Motor
#include "HX711.h"                    // library of Weight Sensor

#define WATER_SENSOR_PIN A0           // Water Sensor     
// #define GREEN_LED 9                // Green LED or Allow Garbage
#define RED_LED 10                    // Red LED or Not Allow Garbage              
#define TEMPORARY_SERVO 5             // Temporary Servo
#define SEGREGATE_SERVO 6             // Segregator Servo
#define IS_BOTTLE_PIN 3               // Bottle IR
#define IS_ACTIVE 2                   // Active IR
#define DOOR_SERVO 7                  // Active IR
#define BUTTON_PIN 8
#define WET_THRESHOLD 100             

// #define LOADCELL_DOUT_PIN 8
// #define LOADCELL_SCK_PIN 9

LiquidCrystal_I2C lcd(0x27, 16, 2);  
Servo temporaryServo;
Servo segregateServo;
Servo doorServo;
HX711 scale;

float calibration_factor = -1000;

bool systemEnabled = false;
bool wetWaste = false;
bool bottleWaste = false;
bool dryWaste = false; 
static bool buttonWasPressed = false;
bool currentButtonState = digitalRead(BUTTON_PIN);

void setup() {
  Serial.begin(9600);

  // button
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  // pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  lcd.init();
  lcd.backlight();

  pinMode(WATER_SENSOR_PIN, INPUT);

  // for ir sensor
  pinMode(IS_BOTTLE_PIN, INPUT);
  pinMode(IS_ACTIVE, INPUT);

  // closeServo.attach(SERVO_PIN);
  temporaryServo.attach(TEMPORARY_SERVO);
  segregateServo.attach(SEGREGATE_SERVO);
  doorServo.attach(DOOR_SERVO);

  resetSystem();
  // testWeight();
}

void resetSystem() {
  digitalWrite(RED_LED, LOW); // ooff
  systemEnabled = false;
  wetWaste = false;
  bottleWaste = false;
  dryWaste = false;

  temporaryServo.write(0);
  segregateServo.write(90);
  doorServo.write(0);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" SEGBIN IS OPEN");
  lcd.setCursor(0, 1);
  lcd.print("   FOR WASTE");
}

void loop() { 
  if(!systemEnabled){
    if (digitalRead(BUTTON_PIN) == HIGH){
      doorServo.write(0);
      delay(5000);
      doorServo.write(90);
      delay(1000);
      int isActive = digitalRead(IS_ACTIVE);

      if (isActive == LOW) {  // no detection
        systemEnabled = true;
        lcd.clear();
        
      } else{
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("  NO TRASH");
        lcd.setCursor(0, 1);
        lcd.print(" DETECTED");
        delay(3000);
        resetSystem();
        return;
      }
    } else{
      return;
    }

  
  }

  // digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);
  

  int waterValue = analogRead(WATER_SENSOR_PIN);
  Serial.print("Water Value: ");
  Serial.println(waterValue);


  lcd.setCursor(0, 0);
  lcd.print("Sorting...");
  delay(3000);

  lcd.setCursor(0, 1);

  if (waterValue > WET_THRESHOLD) {
    wetWaste = true;

  } else {
    int isBottle = digitalRead(IS_BOTTLE_PIN);
    Serial.print("IR Value: ");
    Serial.println(isBottle);

    if (isBottle == 0) {
      bottleWaste = true;

    } else {
      dryWaste = true;
    }
  }



  if(wetWaste){
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Wet Waste");
    segregateServo.write(40); 
    delay(2000);
    temporaryServo.write(180); 
    delay(500);
    temporaryServo.write(0); 
    delay(500);
    temporaryServo.write(180); 
    delay(500);
    temporaryServo.write(0); 
    delay(500);
    temporaryServo.write(180); 
    delay(500);

    resetSystem();
    return;
  }

  if(bottleWaste){
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Bottle Waste");
    segregateServo.write(80); 
    delay(2000);
    temporaryServo.write(180); 
    delay(5000);

    resetSystem();
    return;
  }

  if(dryWaste){
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Dry Waste");
    segregateServo.write(150); 
    delay(2000);
    temporaryServo.write(180); 
    delay(5000);

    resetSystem();
    return;
  }

  delay(500);
}