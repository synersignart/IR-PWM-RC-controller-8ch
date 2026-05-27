//========================CONFIGURATION============================//
#define chanel_number 8  //set the number of chanels
#define default_servo_value 1500  //set the default servo value
#define PPM_FrLen 22500  //set the PPM frame length in microseconds (1ms = 1000µs)
#define PPM_PulseLen 300  //set the pulse length
#define onState 1  //set polarity of the pulses: 1 is positive, 0 is negative
#define sigPin 10  //set PPM signal output pin on the arduino
/*this array holds the servo values for the ppm signal
 change theese values in your code (usually servo values move between 1000 and 2000)*/
int ppm[chanel_number];
//=================================================================//

//=======================IR_REMOTE================================//
#include <IRremote.h>
int RECV_PIN = 11;

IRrecv irrecv(RECV_PIN);
decode_results results;
int codeType = -1; 
unsigned long joystick=0;
unsigned long aux=0;

//===============================================================//

//======================STATUS_LED==============================//
#define red 3
#define blue 2 
#define green 4

int rs=0;
int gs=0;
long int redtimer=millis();
//=============================================================//

//========================Setup===============================//
void setup()
{
  Serial.begin(115200);
  
  //initiallize LED
  pinMode(red,OUTPUT);
  pinMode(blue,OUTPUT);
  pinMode(green,OUTPUT);
  digitalWrite(red,HIGH);
  digitalWrite(blue,HIGH);
  digitalWrite(green,HIGH);

  //initiallize default ppm values
  ppm[0]=1500;
  ppm[1]=1500;
  ppm[2]=1000;
  ppm[3]=1500;
  ppm[4]=1000;
  ppm[5]=1000;
  ppm[6]=1000;
  ppm[7]=1000;

  pinMode(sigPin, OUTPUT);
  digitalWrite(sigPin, !onState);  //set the PPM signal pin to the default state (off)
  
  TCCR1A = 0; // set entire TCCR1 register to 0
  TCCR1B = 0;
  OCR1A = 100;  // compare match register, change this
  TCCR1B |= (1 << WGM12);  // turn on CTC mode
  TCCR1B |= (1 << CS11);  // 8 prescaler: 0,5 microseconds at 16mhz
  TIMSK1 |= (1 << OCIE1A); // enable timer compare interrupt
  sei();
  //initiallize IR receiver
  irrecv.enableIRIn(); // Start the receiver
}
//======================================================//


//==================Decode IR value====================//
void Decode(decode_results *results) 
{
  codeType = results->decode_type;
  
  if (codeType == UNKNOWN) {
        Serial.println("ERRO_RECEIVED_DATA");
        digitalWrite(blue,LOW);
  }
  else 
  {
      if (codeType == NEC){
        aux=results->value;
        digitalWrite(blue,HIGH);
        if(gs%2==0)
        {
           digitalWrite(green,LOW);
           gs++;
        }
        else
        {
           digitalWrite(green,HIGH);
           gs++;
        }
        } 
      else if (codeType == SONY) {} 
      //else if (codeType == SAMSUNG) {}
      //else if (codeType == PANASONIC){}
      //else if (codeType == JVC) {}
      else if (codeType == RC5) 
      {
         joystick=results->value;
         digitalWrite(blue,HIGH);
         if(gs%2==0)
         {
            digitalWrite(green,LOW);
            gs++;
         }
         else
         {
            digitalWrite(green,HIGH);
            gs++;
         }
      } 
      else if (codeType == RC5) {} 
      else 
      {
         //  Serial.print("Unexpected codeType ");
         //  Serial.print(codeType, DEC);
         // Serial.println("");
         digitalWrite(blue,LOW); //turning on blue led    
      }
   }
}
//==================================================//

//========================Loop===================//
void loop() {
  if (irrecv.decode(&results)) 
  {
    Decode(&results);
    irrecv.resume(); // resume receiver
    digitalWrite(red,HIGH);
    redtimer=millis();
   
  }
  else
  {
   
    if(millis()-redtimer>2000)
    {
       aux=0;
      //=========BLINK_RED _LED============//
      digitalWrite(blue,HIGH);
      digitalWrite(green,HIGH);
      if(rs%300<150)
      {
        digitalWrite(red,LOW);
      }
      else
     {
        digitalWrite(red,HIGH);
     }
     if(rs==300)
     {
      rs=0;
     }
     rs++; 
     
   }
}

//======================32bit(RC5)================//    
uint16_t j1 = (joystick>>16)&0x0000FFFF ;
uint16_t j2 = (joystick & 0x0000FFFF);
uint8_t pitchRX=(j1>>8)&0x00FF;
uint8_t rollRX=(j1 & 0x00FF);
uint8_t yawRX=(j2>>8)&0x00FF;
uint8_t throttleRX=(j2 & 0x00FF);
//====================32bit(SONY)=================//
uint16_t a1 = (aux>>16)&0x0000FFFF ;
uint16_t a2 = (aux & 0x0000FFFF);
uint8_t aux1RX=(a1>>8)&0x00FF;
uint8_t aux2RX=(a1 & 0x00FF);
uint8_t aux3RX=(a2>>8)&0x00FF;
uint8_t aux4RX=(a2 & 0x00FF);
//===============map 0-255 to 1000-2000==========//
  
 /*
 you can change the Value to adjust and trim your controllers as see fits how ever its recommended 
 that is change in the Transmitter Element 
 uint8_t ControlTX=map(CONTROL Value, - Power, + Power ,Min Expo,Max Expo)
 */

int pitch=map(pitchRX,0,255,1000,2000);
int roll=map(rollRX,0,255,1000,2000);
int yaw=map(yawRX,0,255,1000,2000);
int throttle=map(throttleRX,0,255,1000,2000);
int aux1=map(aux1RX,0,255,1000,2000);
int aux2=map(aux2RX,0,255,1000,2000);
int aux3=map(aux3RX,0,255,1000,2000);
int aux4=map(aux4RX,0,255,1000,2000);

//==============store in ppm================//
ppm[0]=pitch;
ppm[1]=roll;
ppm[2]=throttle;
ppm[3]=yaw;
ppm[4]=aux1;
ppm[5]=aux2;
ppm[6]=aux3;
ppm[7]=aux4;
//==========uncomment to visualise received value===================//

//Serial.print(pitch);
//Serial.print("  ");
//Serial.print(roll);
//Serial.print("  ");
//Serial.print(yaw);
//Serial.print("  ");
//Serial.print(throttle);
//Serial.print("  ");
//Serial.print(aux1);
//Serial.print("  ");
//Serial.print(aux2);
//Serial.print("  ");
//Serial.print(aux3);
//Serial.print("  ");
//Serial.print(aux4);
//Serial.println();

}


//===============Interrupt of ppm signal generation====================//
ISR(TIMER1_COMPA_vect){  
  static boolean state = true;
  
  TCNT1 = 0;
  
  if(state) {  //start pulse
    digitalWrite(sigPin, onState);
    OCR1A = PPM_PulseLen * 2;
    state = false;
  }
  else{  //end pulse and calculate when to start the next pulse
    static byte cur_chan_numb;
    static unsigned int calc_rest;
  
    digitalWrite(sigPin, !onState);
    state = true;

    if(cur_chan_numb >= chanel_number){
      cur_chan_numb = 0;
      calc_rest = calc_rest + PPM_PulseLen;// 
      OCR1A = (PPM_FrLen - calc_rest) * 2;
      calc_rest = 0;
    }
    else{
      OCR1A = (ppm[cur_chan_numb] - PPM_PulseLen) * 2;
      calc_rest = calc_rest + ppm[cur_chan_numb];
      cur_chan_numb++;
    }     
  }
}
//==========================================================//
