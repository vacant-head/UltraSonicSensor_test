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

int8_t sensor_num = 1;
float dist = 0.f;
bool timeout_flg = false;

float distance1 = 0.f;
float distance2 = 0.f;
float distance3 = 0.f;
float distance4 = 0.f;
float distance5 = 0.f;
float distance6 = 0.f;
float distance7 = 0.f;
float distance8 = 0.f;

float getDistance(int echo)
{
  digitalWrite(trig_pin, LOW);
  delayMicroseconds(2);
  // Sets the trigPin on HIGH state for 10 micro seconds.
  // 将TrigPin设定为高电平状态，持续10微秒。

  digitalWrite(trig_pin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig_pin, LOW);

  // Reads the echoPin, returns the sound wave travel time in microseconds
  // 读取echoPin，返回以微秒为单位的声波移动时间
  float duration = pulseIn(echo, HIGH, 50000);

  float distance = duration * 0.34f / 2.f;
  // タイムアウトになる時間を短くするため最大距離を1000mmにする.スペック上は4500mmまでいける
  if (distance == 0.f)
  {
    // タイムアウト時
    timeout_flg = true;
    return 0;
  }
  if (distance > 1000.f)
  {
    return 1000.f;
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
  pinMode(echo1_pin, INPUT); // Sets the echoPin as an Input. 将 echoPin 设置为输入
  pinMode(echo2_pin, INPUT);
  pinMode(echo3_pin, INPUT);
  pinMode(echo4_pin, INPUT);
  pinMode(echo5_pin, INPUT);
  pinMode(echo6_pin, INPUT);
  pinMode(echo7_pin, INPUT);
  pinMode(echo8_pin, INPUT);
}

void loop()
{
  // 1センサずつ，1ループ毎に順番に距離を取得
  switch (sensor_num)
  {
  case 1:
    dist = getDistance(echo1_pin);
    if (timeout_flg)
    {
      timeout_flg = false;
    }
    else
    {
      distance1 = dist;
    }
    sensor_num++;
    break;
  case 2:
    dist = getDistance(echo2_pin);
    if (timeout_flg)
    {
      timeout_flg = false;
    }
    else
    {
      distance2 = dist;
    }
    sensor_num++;
    break;
  case 3:
    dist = getDistance(echo3_pin);
    if (timeout_flg)
    {
      timeout_flg = false;
    }
    else
    {
      distance3 = dist;
    }
    sensor_num++;
    break;
  case 4:
    dist = getDistance(echo4_pin);
    if (timeout_flg)
    {
      timeout_flg = false;
    }
    else
    {
      distance4 = dist;
    }
    sensor_num = 1;
    break;
  }
  // switch (sensor_num)
  // {
  // case 1:
  //   dist = getDistance(echo1_pin);
  //   distance1 = dist;
  //   sensor_num++;
  //   break;
  // case 2:
  //   dist = getDistance(echo2_pin);
  //   distance2 = dist;
  //   sensor_num++;
  //   break;
  // case 3:
  //   dist = getDistance(echo3_pin);
  //   distance3 = dist;
  //   sensor_num++;
  //   break;
  // case 4:
  //   dist = getDistance(echo4_pin);
  //   distance4 = dist;
  //   sensor_num = 1;
  //   break;
  // }

  Serial.printf("%f:%f:%f:%f\n", distance1, distance2, distance3,distance4);

  // interval = preinterval + CONTROL_PERIOD;
  // while (interval > micros())
  // {
  //   ;
  // }
  // preinterval = micros();
}