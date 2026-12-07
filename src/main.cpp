#include <SPI.h>
#include <Arduino.h>
#include <U8g2lib.h>

const uint8_t SCK1 = 16;
const uint8_t MOSI1 = 17;
const uint8_t RST = 18;
const uint8_t DC = 19;
const uint8_t CS = 21;

U8G2_SSD1306_128X32_UNIVISION_F_4W_HW_SPI u8g2(U8G2_R0, CS, DC, RST);

uint8_t si = 0;
uint8_t mi = 0;
_Bool isim = 0;

int set_timer(int s) {
  uint64_t new_t = millis() + s*1000;
  while(1) {
      delay(350);
      if (millis()>=new_t || analogRead(34)>=4090){
        break;
      }
      u8g2.clearDisplay();
      u8g2.setCursor(37,23);
      ((new_t - millis())/60000)<10 ? u8g2.print("0") : 0;
      u8g2.print((new_t - millis())/60000);
      u8g2.print(":");
      (((new_t - millis())%60000)/1000)<10 ? u8g2.print("0") : 0;
      u8g2.print(((new_t - millis())%60000)/1000);
      u8g2.sendBuffer();
    delay(650);
  }

  uint64_t ld = millis() + 7*1000;
  u8g2.clearDisplay();
  u8g2.setCursor(16,24);
  u8g2.print("TIME'S UP!");
  u8g2.sendBuffer();
  while(1) {
      digitalWrite(23, HIGH);
      if (millis()>=ld){
        digitalWrite(23, LOW);
        break;
      }
      delay(150);
      digitalWrite(23, LOW);
      delay(150);
  }
  u8g2.clearDisplay();
  u8g2.setCursor(2,24);
  u8g2.print("PRESS BUTTON");
  u8g2.sendBuffer();
  isim = 0;
  return 1;
}

int O1_stdin(int isim, int mi, int si){
  u8g2.clearDisplay();
  u8g2.setCursor(40,31);
  mi<10 ? u8g2.print("0") : 0;
  u8g2.print(mi);
  u8g2.print(':');
  si<10 ? u8g2.print("0") : 0;
  u8g2.print(si);
  u8g2.setCursor(31,14);
  isim ? u8g2.print("MINUTES") : u8g2.print("SECONDS");
  u8g2.sendBuffer();
  return 1;
}

void setup() {
  Serial.begin(115200);
  SPI.begin(SCK1, -1, MOSI1, CS);

  pinMode(26,OUTPUT);
  pinMode(23, OUTPUT);
  digitalWrite(23,LOW);
  digitalWrite(26,HIGH);

  u8g2.begin();
  u8g2.enableUTF8Print();
  u8g2.setFont(u8g2_font_10x20_t_cyrillic);
  u8g2.clearBuffer();
  O1_stdin(isim,mi,si);
}

void loop() {
  if (analogRead(34)) {
    delay(52);
    if (analogRead(34)>=1850 && analogRead(34)<=1930) { // -1 значения
      isim ? (mi ? mi-- : 0) : (si ? si-- : 0);
      O1_stdin(isim,mi,si);
      while (analogRead(34))
      {
        delay(20);
      }
    }
    else if(analogRead(34)>=1200 && analogRead(34)<=1250) { // +1 значения
      isim ? (mi<255 ? mi++ : 0) : (si<59 ? si++ : 0);
      O1_stdin(isim,mi,si);
      while (analogRead(34))
      {
        delay(20);
      }
    }
    else if(analogRead(34)>=4090) { // вперед
      isim ? ((mi+si)>0 ? set_timer(mi*60+si) : 0) : isim=1;
      isim ? O1_stdin(isim,mi,si) : 0;
      while (analogRead(34))
      {
        delay(20);
      }
    }
    else if(analogRead(34)>=2300 && analogRead(34)<=2350) { // назад
      isim=0;
      O1_stdin(isim,mi,si);
      while (analogRead(34))
      {
        delay(20);
      }
    }
  }

}