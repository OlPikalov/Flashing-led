#include<Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int buttonPinRed = 5;
const int buttonPin = 4;      
const int ledPin = 15;       
bool temp = false;            
int buttonState = 0, lastButtonState = 0, buttonStateRed = 0, count;         

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT);
  pinMode(buttonPinRed,INPUT_PULLUP);
  digitalWrite(ledPin,LOW);
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println("Unable to find OLED display");
    for(;;); 
    
  }
  display.clearDisplay();
  display.setTextSize(2);      
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0); 
  display.println("Start");
  display.display(); 
  delay(1000);   
}

void loop() {
  count = 0;  
  display.clearDisplay();
  display.display(); 
  delay(1000);
  temp = false;
  buttonStateRed = digitalRead(buttonPinRed);
  if (buttonStateRed == LOW) {
    count = 0;
    display.clearDisplay();
    display.setTextSize(2);      
    display.setCursor(0,0); 
    display.println("Start counting");
    display.display();
    delay(1000);
    buttonStateRed = digitalRead(buttonPinRed);
      while (buttonStateRed != LOW){
        temp = true;
        buttonState = digitalRead(buttonPin);
        if (buttonState == LOW && lastButtonState == HIGH) {
          count++;
          delay(100); 
          display.clearDisplay();
          display.setTextSize(1);      
          display.setCursor(0,0); 
          display.println("Count: " + String(count));
          display.display();
        }
        lastButtonState = buttonState;
        buttonStateRed = digitalRead(buttonPinRed);
      }
      
  }
  while (count != 0) {
    digitalWrite(ledPin, HIGH);
    delay(500);
    digitalWrite(ledPin, LOW);
    delay(500);
    count--;
    display.clearDisplay();
    display.setCursor(0,0); 
    display.println("Count: " + String(count));
    display.display();
  }
  buttonStateRed = digitalRead(buttonPinRed);
  while(buttonStateRed != LOW && temp ==  true){
    display.clearDisplay();
    display.setCursor(0,0); 
    display.println("End of the program");
    display.println("Press red button to restart");
    display.display();
    buttonStateRed = digitalRead(buttonPinRed);
}
}