#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <Adafruit_SSD1306.h>

const int8_t buzz = 7;
const int8_t switch1 = 9;
const int8_t switch2 = 10;
Adafruit_SH1106G display1(128, 64, &Wire,  -1); 
Adafruit_SSD1306 display2(128, 64, &Wire1, -1); 
int lasts1 = HIGH;

unsigned long mtime = 0;
unsigned long ntime = 300000;
unsigned long xtime = 0;
unsigned long ytime = 0;
bool mtime_lock = true;
bool isrunning = false;
unsigned long prevmillis = 0;
unsigned long now = 0;
unsigned long slice = 0;

void setup() {

Serial.begin(115200);

Wire.begin(5,4);

Wire1.begin(15,16);


display1.begin(0x3C, true);                   
display2.begin(SSD1306_SWITCHCAPVCC, 0x3C);   

pinMode (switch1,INPUT_PULLUP);
pinMode (switch2,INPUT_PULLUP);
pinMode (buzz,OUTPUT);

digitalWrite(buzz,HIGH);
delay(3000000);
digitalWrite(buzz,LOW);

}

void loop() {


display2.setTextColor(1);	
display2.setTextSize(2);	
display2.setCursor(1, 1);

display1.setTextColor(1);	
display1.setTextSize(2);	
display1.setCursor(25, 34);


int s1 = digitalRead(switch1); // Returns HIGH (1) when open, LOW (0) when pressed
int s2 = digitalRead(switch2);


display1.clearDisplay();
display2.clearDisplay();


if ((s1 == LOW) && (lasts1 == HIGH) && (ntime>0)){
  isrunning = !isrunning;
  delay(30);
  
  prevmillis = millis();
  

}
if (isrunning == true){
  now = millis();
  slice = now - prevmillis;
  if (ntime > slice){
    ntime = ntime - (slice);
    
  }
  else{
  ntime = 0;
  digitalWrite(buzz,HIGH);
  delay(10000);
  digitalWrite(buzz,LOW);
  isrunning = false;
  }
  prevmillis = now;
}


xtime = ntime/60000;
ytime = (ntime %60000)/1000;

display1.print(xtime);
display1.print(":");
display1.print(ytime);

display2.print("Hello world ");

display1.display();
display2.display();
lasts1 = s1;


}


