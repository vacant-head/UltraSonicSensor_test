#include <Arduino.h>

#define CONTROL_PERIOD 100000
unsigned long interval = 0;
unsigned long preinterval = 0;
int ccount = 0;

#define TRIG_PIN 13
#define ECHO1_PIN 12
#define ECHO2_PIN 14
#define ECHO3_PIN 27
#define ECHO4_PIN 26
#define ECHO5_PIN 25
#define ECHO6_PIN 33
#define ECHO7_PIN 32
#define ECHO8_PIN 35
#define EMS_PIN 34 //プルアップでESP32と接続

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

bool emsState = true;

float getDistance(int echo); //センサーの値よむやつ,M5Stack公式のライブラリ参考

void setup()
{
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT); // Sets the trigPin as an Output. 将 TrigPin 设置为输出
  pinMode(ECHO1_PIN, INPUT); // Sets the echoPin as an Input. 将 echoPin 设置为输入
  pinMode(ECHO2_PIN, INPUT);
  pinMode(ECHO3_PIN, INPUT);
  pinMode(ECHO4_PIN, INPUT);
  pinMode(ECHO5_PIN, INPUT);
  pinMode(ECHO6_PIN, INPUT);
  pinMode(ECHO7_PIN, INPUT);
  pinMode(ECHO8_PIN, INPUT);
  pinMode(EMS_PIN, INPUT);
}

void loop()
{
  // 1センサずつ，1ループ毎に順番に距離を取得
  switch (sensor_num)
  {
  case 1:
    dist = getDistance(ECHO1_PIN);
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
    dist = getDistance(ECHO2_PIN);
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
    dist = getDistance(ECHO3_PIN);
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
    dist = getDistance(ECHO4_PIN);
    if (timeout_flg)
    {
      timeout_flg = false;
    }
    else
    {
      distance4 = dist;
    }
    sensor_num++;
    break;
  case 5:
    dist = getDistance(ECHO5_PIN);
    if (timeout_flg)
    {
      timeout_flg = false;
    }
    else
    {
      distance5 = dist;
    }
    sensor_num++;
    break;
  case 6:
    dist = getDistance(ECHO6_PIN);
    if (timeout_flg)
    {
      timeout_flg = false;
    }
    else
    {
      distance6 = dist;
    }
    sensor_num++;
    break;
  case 7:
    dist = getDistance(ECHO7_PIN);
    if (timeout_flg)
    {
      timeout_flg = false;
    }
    else
    {
      distance7 = dist;
    }
    sensor_num++;
    break;
  case 8:
    dist = getDistance(ECHO8_PIN);
    if (timeout_flg)
    {
      timeout_flg = false;
    }
    else
    {
      distance8 = dist;
    }
    sensor_num = 1;
    break;
  }
  emsState = digitalRead(EMS_PIN);

  Serial.printf("%d:%d:%d:%d:%d:%d:%d:%d\n", (int)distance1, (int)distance2, (int)distance3, (int)distance4, (int)distance5, (int)distance6, (int)distance7, (int)distance8);
  Serial.printf("EMS State: %d\n", emsState);

  // interval = preinterval + CONTROL_PERIOD;
  // while (interval > micros())
  // {
  //   ;
  // }
  // preinterval = micros();
}

float getDistance(int echo)
{
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  // Sets the trigPin on HIGH state for 10 micro seconds.
  // 将TrigPin设定为高电平状态，持续10微秒。

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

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