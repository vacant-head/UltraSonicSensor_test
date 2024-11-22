#include <Arduino.h>

#define CONTROL_PERIOD 100000
unsigned long interval = 0;
unsigned long preinterval = 0;
int ccount = 0;

#define trig_pin 13
#define echo1_pin 12
#define echo2_pin 14
#define echo3_pin 27
#define echo4_pin 26
#define echo5_pin 25
#define echo6_pin 33
#define echo7_pin 32
#define echo8_pin 35

float Distance = 0.f;

float getDistance(int trig, int echo)
{
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  // Sets the trigPin on HIGH state for 10 micro seconds.
  // 将TrigPin设定为高电平状态，持续10微秒。

  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  // Reads the echoPin, returns the sound wave travel time in microseconds
  // 读取echoPin，返回以微秒为单位的声波移动时间
  float duration = pulseIn(echo, HIGH);

  float distance = duration * 0.34f / 2.f;
  if (distance > 4500.f)
  {
    return 4500.f;
  }
  else
  {
    return distance;
  }
}

void setup()
{
  Serial.begin(115200);
  pinMode(trig_pin, OUTPUT); // Sets the trigPin as an Output. 将 TrigPin 设置为输出
  pinMode(echo1_pin, INPUT);  // Sets the echoPin as an Input. 将 echoPin 设置为输入
}

void loop()
{
  Distance = getDistance(trig_pin, echo1_pin);
  
  Serial.printf("%f:%d\n", Distance,preinterval);

  interval = preinterval + CONTROL_PERIOD;
  while (interval > micros())
  {
    ;
  }
  preinterval = micros();
}