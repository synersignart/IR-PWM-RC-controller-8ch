//==========================IR Library===========================//
#include <IRremote.h>
//================Configure The Input Pins======================//
/* Assign pins for specific Function of your Joystics , Knobs and Switches */
#define pitch A2
#define roll  A1
#define yaw   A3
#define throttle  A0
#define aux1 4
#define aux2 5
#define aux3 A4
#define aux4 A5

/* Assign pins for specific Function of your LEDs ,Relays and Command outputs */
#define red 11 //RBG LED Is Comman Anode 
#define blue 9
#define green 10
#define arm_disarm 13

/* Assign pins for specific Function of your IR LEDs and Lasers */
IRsend irsend;//By Default The IR LED Is D3

int aux1val=0;
int aux2val=0;
int aux1TX=0;
int aux2TX=0;

//================Correction Variable Trims===========//
/* If received value is not exactly middle(1500), include the +/- correction value*/
int PitchCorrection=-69;
int RollCorrection=68;
//int ThrottleCorrection=25;// Mid stick
int ThrottleCorrection=-80;// lower throttle
int YawCorrection=76;
int Aux3Correction=20;
int Aux4Correction=0;

void setup() {
  pinMode(pitch,INPUT);
  pinMode(roll,INPUT);
  pinMode(yaw,INPUT);
  pinMode(throttle,INPUT);
  pinMode(aux1,INPUT_PULLUP);
  pinMode(aux2,INPUT_PULLUP);
  pinMode(aux3,INPUT);
  pinMode(aux4,INPUT);
  pinMode(red,OUTPUT);
  pinMode(blue,OUTPUT);
  pinMode(green,OUTPUT);
  pinMode(arm_disarm,OUTPUT);
  digitalWrite(red,HIGH);
  digitalWrite(blue,HIGH);
  digitalWrite(green,HIGH);
  digitalWrite(arm_disarm,LOW);

  Serial.begin(9600);
}

void loop() {
  //============Reading Joystick Analog Data===========//
  
  /* Ch1-Ch4 are main Control of 4 axis of movment of your drone */
  
  int pitchVal=analogRead(pitch);
  int rollVal=analogRead(roll);
  int yawVal=analogRead(yaw);
  int throttleVal=analogRead(throttle);
  //===============Converting To 8Bit Values==========//
  
 /*you can change the Value to adjust and trim your controllers as see fits*/
 /* uint8_t ControlTX=map(CONTROL Value,Min Expo,Max Expo , - Power, + Power)+ Correction Trims*/
 
  uint8_t pitchTX=map(pitchVal,0,1000,255,0)+PitchCorrection;//Normal
  //uint8_t pitchTX=map(pitchVal,0,1023,255,0)+PitchCorrection;//Reverse
  
  //uint8_t rollTX=map(rollVal,0,1023,255,0)+RollCorrection;//Normal
  uint8_t rollTX=map(rollVal,0,1000,0,255)+RollCorrection;//Reverse
  
  //uint8_t yawTX=map(yawVal,0,1000,255,0)+YawCorrection;//Normal
  uint8_t yawTX=map(yawVal,0,1023,0,255)+YawCorrection;//Reverse
  
  //uint8_t throttleTX=map(throttleVal,0,1023,255,0)+ThrottleCorrection;//Normal
  uint8_t throttleTX=map(throttleVal,0,600,0,255)+ThrottleCorrection; //Reverse
  
  //=============Merging As Single 32Bit Data========//
  uint32_t j1 = ((pitchTX<<8) | rollTX);
  uint32_t j2 = (yawTX<<8) | throttleTX;
  j2=j2 & 0x000FFFF;
  uint32_t joystick = (j1<<16) | j2;
        
  irsend.sendRC5(joystick,32); //Transmitting The Joystick Data
  delay(26);
 
 //================= Reading Aux Analog Data ===============//

  /* Ch5-Ch8 are main Control of 4 Aux modes for your drone */
  
  /* Ch5-Ch6 are Buttons */
  /* Ch7-Ch8 are Knobs */
  
 //=================Reading Aux1 Button===============//
 if(digitalRead(aux1)==LOW)
 {
  aux1val++;
 }
 if(aux1val%2== 0)
 {
  aux1TX=0;
  digitalWrite(arm_disarm,LOW);
    aux1TX=0;
  digitalWrite(arm_disarm,LOW);
 }
 else
 {
  digitalWrite(arm_disarm,HIGH);
  aux1TX=255;
 }

 //=================Reading Aux2 Button===============//
 if(digitalRead(aux2)==LOW)
 {
  aux2val++;
 }
 if(aux2val%3==0)
 {
  aux2TX=0;
  digitalWrite(red,HIGH);
  digitalWrite(blue,LOW);
  digitalWrite(green,HIGH);
 }
 else if(aux2val%3==1)
 {
  aux2TX=127;
  digitalWrite(red,HIGH);
  digitalWrite(blue,HIGH);
  digitalWrite(green,LOW);
 }
 else
 {
  aux2TX=255;
  digitalWrite(red,LOW);
  digitalWrite(blue,HIGH);
  digitalWrite(green,HIGH);
 }
 //============Reading Analog Data============//
  int aux3val=analogRead(aux3);
  int aux4val=analogRead(aux4);

    
 /*you can change the Value to adjust and trim your controllers as see fits*/
 /* uint8_t ControlTX=map(CONTROL Value,Min Expo,Max Expo , - Power, + Power)+ Correction Trims*/
  
  uint8_t aux3TX=map(aux3val,0,250,0,255)+Aux3Correction;
  uint8_t aux4TX=map(aux4val,0,1023,0,255)+Aux4Correction;
  
  //=========Merging As Single 32Bit Data========//
  uint32_t a1 = ((aux1TX<<8) | aux2TX);
  uint32_t a2 = (aux3TX<<8) | aux4TX;
  a2=a2 & 0x000FFFF;
  uint32_t aux = (a1<<16) | a2;
  
  irsend.sendNEC(aux,32);//Transmitting Signal 
  delay(26);


//=============Printing The Value============//
//=====uncomment to debug the output========//

Serial.print(pitchTX);Serial.print(" ");
Serial.print("  ");
Serial.print(rollTX);Serial.print(" ");
Serial.print("  ");
Serial.print(throttleTX);Serial.print(" ");
Serial.print("  ");
Serial.print(yawTX);Serial.print(" ");
Serial.println();
//Serial.print(aux1TX);Serial.print(" ");
//Serial.print(aux2TX);Serial.print(" ");
//Serial.print(aux3TX);Serial.print(" ");
//Serial.print(aux4TX);Serial.print(" ");
//Serial.print(pitchTX);Serial.println();

}
 
