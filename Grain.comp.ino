#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 13
#define DHTTYPE DHT11 


#define GREEN_PIN 5
#define RED_PIN 7


#define FAN_PIN 3 


const float HUM_GOOD = 60.0;     
const float HUM_MODERATE = 70.0; 

LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(RED_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT); 
  
  lcd.init();
  lcd.backlight();
  
  dht.begin();
  delay(2000); 
}

void loop() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  
  if (isnan(humidity) || isnan(temperature)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error   ");
    digitalWrite(FAN_PIN, LOW); 
    digitalWrite(RED_PIN, HIGH);
    digitalWrite(GREEN_PIN, LOW);
    return;
  }

  
  lcd.setCursor(0, 0);
  lcd.print("Hum: ");
  lcd.print(humidity, 0); 
  lcd.print("% ");

  
  lcd.setCursor(0, 1);
  lcd.print("Temp: ");
  lcd.print(temperature, 1);
  lcd.print((char)223); 
  lcd.print("C    ");

  
  if (humidity < HUM_GOOD) {
    
    lcd.setCursor(9, 0); 
    lcd.print("Good "); 

    
    digitalWrite(RED_PIN, LOW);
    digitalWrite(GREEN_PIN, HIGH);
    digitalWrite(FAN_PIN, LOW); 
    delay(2000); 
  } 
  else if (humidity > HUM_GOOD && humidity <= HUM_MODERATE) {
    
    lcd.setCursor(9, 0);
    lcd.print("Mod  "); 

    
    digitalWrite(FAN_PIN, HIGH); 
    digitalWrite(RED_PIN, HIGH); 
    
    
    for (int i = 0; i < 200; i++) {
      digitalWrite(GREEN_PIN, HIGH);
      delay(3); 
      digitalWrite(GREEN_PIN, LOW);
      delay(7); 
    }
  } 
  else { 
    
    lcd.setCursor(9, 0);
    lcd.print("Bad  "); 

  
    digitalWrite(RED_PIN, HIGH);
    digitalWrite(GREEN_PIN, LOW);
    digitalWrite(FAN_PIN, HIGH); 
    delay(2000); 
  }
}
