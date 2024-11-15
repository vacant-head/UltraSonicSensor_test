#include <Arduino.h>

#define CONTROL_PERIOD 100000
unsigned long interval = 0;
unsigned long preinterval = 0;
int ccount = 0;

#define front_trig_pin 2
#define front_echo_pin 4
#define back_echo_pin 16
#define back_echo_pin 17
#define left_echo_pin 18
#define left_echo_pin 19
#define right_echo_pin 21
#define right_echo_pin 22
#define frontleft_echo_pin 23
#define frontleft_echo_pin 13
#define frontright_echo_pin 14
#define frontright_echo_pin 27
#define backleft_echo_pin 26
#define backleft_echo_pin 25
#define backright_echo_pin 33
#define backright_echo_pin 32

#define trig_pin 26
#define echo_pin 27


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
  pinMode(echo_pin, INPUT);  // Sets the echoPin as an Input. 将 echoPin 设置为输入
}

void loop()
{
  Distance = getDistance(trig_pin, echo_pin);
  
  Serial.printf("%f:%d\n", Distance,preinterval);

  interval = preinterval + CONTROL_PERIOD;
  while (interval > micros())
  {
    ;
  }
  preinterval = micros();
}