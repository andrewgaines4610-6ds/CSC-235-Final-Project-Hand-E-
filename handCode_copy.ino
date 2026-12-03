#include <Adafruit_NeoPixel.h>

#include <Servo.h>

Adafruit_NeoPixel strip(12,8);
uint32_t white = strip.Color(255,255,255);
uint32_t blue = strip.Color(0,30,255);
uint8_t animationStep = 0;

Servo thumb1; 
Servo index2; 
Servo middle3; 
Servo ring4; 
Servo pinky5; 
Servo wrist6; 


int thumb;
int index;
int middle;
int ring;
int pinky;
int wrist;

int threshold1 = 988; //open 
int threshold2 = 1000; //close

boolean indexClosed = false; 
boolean thumbClosed = false; 
boolean middleClosed = false;
boolean ringClosed = false; 
boolean pinkyClosed = false; 

int jointTime = 1200;
int thumbTime = 1000;



int flexPin1 = A0;
int flexPin2 = A1;
int flexPin3 = A2;
int flexPin4 = A3;
int flexPin5 = A4;
int flex1Reading = 0;
int flex2Reading = 0;
int flex3Reading = 0;
int flex4Reading = 0;
int flex5Reading = 0;

int state = 0;

uint32_t myColor = strip.Color(255,0,0);


void setup() {
  // put your setup code here, to run once:
 
thumb1.attach(6);
index2.attach(10);
middle3.attach(3);
ring4.attach(9);
pinky5.attach(5);
wrist6.attach(11);

  

strip.begin();
Serial.begin(9600);

runThrough();
  
}

void loop() {
  
  strip.clear();
  
  delay(200);
  flex1Reading = (analogRead(flexPin1));
  flex2Reading = (analogRead(flexPin2));
  flex3Reading = (analogRead(flexPin3));
  flex4Reading = (analogRead(flexPin4));
  flex5Reading = (analogRead(flexPin5));
  
  
  /////////////////////////////////////////////////////////thumb
  // thumb = map(flex1Reading,938,1023,90,110);
  // Serial.println(flex1Reading); 
  // delay(100);
  // thumb1.write(thumb);
  
 if (!thumbClosed && flex1Reading >= threshold2){
  Serial.println("turn 110, thumb close");
  //Serial.println(flex1Reading);
thumb1.write(130);
delay(thumbTime);
thumb1.write(90);
 thumbClosed = true;
 }
  else if( thumbClosed == true && flex1Reading <= threshold1){
  Serial.println("turn 80"); 
thumb1.write(80);
delay(thumbTime);
thumb1.write(90); 
thumbClosed = false; 

  }
  
  ///////////////////////////////////////////////////////////////////index
 if (!indexClosed && flex2Reading >= threshold2){
  Serial.println("turn 110, index close");
  //Serial.println(flex2Reading);
index2.write(130);
delay(jointTime);
index2.write(90);
 indexClosed = true;
 }
  else if( indexClosed == true && flex2Reading <= threshold1){
  Serial.println("turn 80"); 
index2.write(80);
delay(jointTime);
index2.write(90); 
indexClosed = false; 

  }

  //////////////////////////////////////////////////////////////////////middle


 if (!middleClosed && flex3Reading >= threshold2){
  Serial.println("middleClose");
  Serial.println(flex3Reading);
middle3.write(130);
delay(jointTime);
middle3.write(90);
 middleClosed = true;
 }
  else if( middleClosed == true && flex3Reading <= threshold1){
  Serial.println("turn 80"); 
middle3.write(80);
delay(jointTime);
middle3.write(90); 
middleClosed = false; 

  }

  ////////////////////////////////////////////////////////////////////////ring


   if (!ringClosed && flex4Reading >= threshold2){
  Serial.println("ringclose");
 // Serial.println(flex4Reading);
ring4.write(130);
delay(jointTime);
ring4.write(90);
 ringClosed = true;
 }
  else if( ringClosed == true && flex4Reading <= threshold1){
  Serial.println("turn 80"); 
ring4.write(80);
delay(jointTime);
ring4.write(90); 
ringClosed = false; 

   }
  ///////////////////////////////////////////////////////////////////////pinky
  // pinky = map(flex5Reading,938,1023,0,180);
  // //Serial.println(flex5Reading); 
  // delay(100);
  // pinky5.write(pinky); 

  if (!pinkyClosed && flex5Reading >= threshold2){
  Serial.println("pinky close");
  Serial.println(flex5Reading);
pinky5.write(80);
delay(1800);
pinky5.write(90);
pinkyClosed = true;
 }
  else if( pinkyClosed == true && flex5Reading <= threshold1){
  Serial.println("turn 80"); 
pinky5.write(130);
delay(300);
pinky5.write(90); 
pinkyClosed = false; 

  } 


  
 //////////////////////////////////////////////////wristTurning 
  // if (flex1Reading >= 900 && flex2Reading >= 900){
  //   wrist6.write(110);
    //Serial.println ("jsut words");
    /*int index = 0; //degrees of rotaiotn?
    for( int i = index; i<=270; i++){
      wrist6.write(i);
      delay(50);
    }
  } 
  if (flex1Reading >= 900 && flex5Reading >= 900){
    //Serial.println ("jsut words");
   wrist6.write(80);
    
  }  
  if (flex1Reading <= 900 && flex5Reading <= 900 && flex2Reading <= 900){
    //Serial.println ("jsut words");
    
      wrist6.write(90);
      delay(50);
    
  }  
   */
  ////////////////////////////////////////////////////neopixel
  //travelingLight(myColor, 300);
  //randomDisco(); 
  strip.setPixelColor(12,blue);
  
if (thumbClosed == true && ringClosed== true && pinkyClosed == true){
 randomDisco();
}
 
 
}
  
  void stop(){
    thumb1.write(90);
    index2.write(90);
    middle3.write(90);
    ring4.write(90);
    pinky5.write(90);
    wrist6.write(90);
    
  }
  void runThrough() {
thumb1.write(130);
delay(thumbTime);
thumb1.write(90);
thumb1.write(80);
delay(thumbTime);
thumb1.write(90); 

index2.write(130);
delay(jointTime);
index2.write(90);
index2.write(80);
delay(jointTime);
index2.write(90); 

middle3.write(130);
delay(jointTime);
middle3.write(90);
middle3.write(80);
delay(jointTime);
middle3.write(90); 

ring4.write(130);
delay(jointTime);
ring4.write(90);
ring4.write(80);
delay(jointTime);
ring4.write(90); 

pinky5.write(80);
delay(1800);
pinky5.write(90);
pinky5.write(130);
delay(300);
pinky5.write(90); 

  }

void travelingLight(uint32_t c, int waitTime){
static int index = 0;
strip.clear();
strip.setPixelColor(index,c);
strip.show();

delay(waitTime);
index++;
if (index >= strip.numPixels()){          //or index %= strip.numPixels();
index = 0;

}
}
  



void rainbowChase(){
  static int index =0; 
  strip.clear();
  for (int i = 1; i<= 12; i++) {
    
  }
}

void alternateStrip(int startIndex, int endIndex, uint32_t aC1, uint32_t aC2, uint32_t aC3 ){

for (int i = startIndex; i <= endIndex; i++){
if( i%3 ==0){
  strip.setPixelColor(i,aC1);
}
else if ( i%3 == 1){
  strip.setPixelColor(i,aC2);
}
else if( i%3 == 2){
  strip.setPixelColor(i,aC3);
}
}
strip.show();

} 



uint32_t blendColor(uint32_t color1, uint32_t color2, int amount) {
  int red1 = (color1 >> 16) & 255;
  int green1 = (color1 >> 8) & 255;
  int blue1 = color1 & 255;

  int red2 = (color2 >> 16) & 255;
  int green2 = (color2 >> 8) & 255;
  int blue2 = color2 & 255;

  int red = map(amount, 0, 255, red1, red2);
  int green = map(amount, 0, 255, green1, green2);
  int blue = map(amount, 0, 255, blue1, blue2);

  return strip.Color(red, green, blue);
}




void fadePalette(uint32_t palette[], int paletteSize,
                 int speed, int spread) {
  for (int i = 0; i < strip.numPixels(); i++) {
    int position = (i * spread + animationStep * speed) % 256;

    int section = position * paletteSize / 256;
    int nextSection = (section + 1) % paletteSize;

    int sectionStart = section * 256 / paletteSize;
    int sectionEnd = (section + 1) * 256 / paletteSize;

    int amount = (position - sectionStart) * 255 /
                 (sectionEnd - sectionStart);

    strip.setPixelColor(
      i, blendColor(palette[section], palette[nextSection], amount)
    );
  }
  strip.show();
  animationStep++;
}

void randomDisco() {
  uint32_t colors[] = {
    strip.Color(180, 0, 55),
    strip.Color(0, 100, 180),
    strip.Color(100, 0, 180),
   strip.Color(180, 65, 0),
    strip.Color(0, 160, 65),
    strip.Color(150, 150, 150)
  };

  fadePalette(colors, 6, 2, 3);
}
  
 ////////////////////////////////////state machine grave yard 
  /*  switch (state){
    case 0: //light white resting
    	Serial.println("resting");
      thumb1.write(0);
      index2.write(0);
      middle3.write(0);
      ring4.write(0);
      pinky5.write(0);
    
    strip.clear();
strip.setPixelColor(16,white);
strip.show();
    
    break;
    
    case 1:
    	Serial.println("peace");
      thumb1.write(180);
      index2.write(0);
      middle3.write(0);
      ring4.write(180);
      pinky5.write(180);
    // add traveling lifht with rainbow moving
    break;
    
    default:
    	Serial.println("in state default");
    break;
  }*/
  
  
  