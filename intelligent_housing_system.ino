#include <SoftwareSerial.h>

#include "TM1637.h"
#include <Servo.h> //引入舵机库
#include "LiquidCrystal_I2C.h"
#include "dht.h"
#include <IRremote.h>
#include <TaskScheduler.h>

#define DHTPIN 13
#define DHTTYPE DHT11
#define IS_scord 500
#define window_close 90
#define window_open 0
#define rain_scord 80
#define delay_time 5
#define MAX_TIMER 100000000
#define somke_index 200
#define test_tempe 200

#include<SoftwareSerial.h>
SoftwareSerial mySerial(11, 12);  // RX, TX





//const byte PIN_CLK = 11; // 定义 CLK 引脚
//const byte PIN_DIO = 12; // 定义 DIO 引脚



int pushButton_touch = 8; 
int beep = 3; //设置蜂鸣器控制引脚为 3 号
int pushButton_pesonsense = 4; //设置信号输出到 4 号引脚
int LED = 10;
int IR = 2;
int8_t TimeDisp[] = {0x00,0x00,0x00,0x00};
int Smoke = A1;
int Rain = A2;
int RECV_PIN = A3;
int sub_state=0;
int fan_state=0;
//TM1637 display(PIN_CLK, PIN_DIO);

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27,20,4); // 设置 LCD 的 IIC 地址为 0x27
Servo myservo1; // 创建一个伺服电机对象
Servo myservo2; // 创建一个伺服电机对象
IRrecv irrecv(RECV_PIN); //初始化一个接收对象
decode_results results; //接收数据变量

Scheduler runner;



void t1Callback();
void t2Callback();

Task t1(1000, TASK_FOREVER, &t1Callback);
Task t2(5000, TASK_FOREVER, &t2Callback);



void t2Callback() 
{
  if(sub_state==0)
  {
    lcd.setCursor(1,0);
    lcd.print(" Konwledge Is  ");
    lcd.setCursor(1,1);
    lcd.print("   Infinite     ");
    sub_state=1;
    //delay(1500);
  }
  else if(sub_state==1)
  {
    sub_state=0;
    DHT();
  }
  else
  {
    lcd.backlight();
    lcd.setCursor(1,0);
    lcd.print("Welcome Go Home");
    lcd.setCursor(1,1);
    lcd.print("                  ");
    delay(delay_time);
    sub_state=0;

  }
  
  
}




void setup() {

 mySerial.begin(115200);
  
 Serial.begin(9600);
 pinMode(pushButton_touch, INPUT); //设置该接口为输入模式
 pinMode(beep, OUTPUT); //设置该接口为输出模式
 pinMode(pushButton_pesonsense, INPUT); //设置该接口为输入模块
 pinMode(LED, OUTPUT);
 pinMode(IR, INPUT);
 myservo1.attach(6);
 myservo2.attach(9);

// display.init(); // 初始化数码管
 pinMode(5, OUTPUT);
// display.set(BRIGHT_TYPICAL); // 设置数码管亮度为 100%

  TimeDisp[0] = 1;
  TimeDisp[1] = 2;
  TimeDisp[2] = 3;
  TimeDisp[3] = 4;

 lcd.init(); // 初始化屏幕
 // 显示信息到 LCD 屏幕上
 lcd.backlight();
 lcd.setCursor(1,0);
 lcd.print(" Are You Happy   ");
 lcd.setCursor(1,1);
 lcd.print("     Today?    ");

//  Serial.println(F("DHTxx test!"));

  dht.begin();


  irrecv.enableIRIn();
//    Serial.println("Enabled IRin");



//  Serial.println("Scheduler TEST");
    
    runner.init();
//    Serial.println("Initialized scheduler");
    
    runner.addTask(t1);
//    Serial.println("added t1");
    
    runner.addTask(t2);
//    Serial.println("added t2");
    
    t1.enable();
//    Serial.println("Enabled t1");
    t2.enable();
//    Serial.println("Enabled t2");
}


void Rain_f()
{
 //检测是否下雨
 if(analogRead(Rain) > rain_scord)
 {
 myservo2.write(window_close); //关闭窗户
 Serial.println("raining");
 }
 else
 {
 myservo2.write(window_open); //打开窗户
 Serial.println("not raining");

 }
}




void ring()
{
 int buttonState_touch = digitalRead(pushButton_touch); //读取该接口的输出状态//判断按键状态，控制蜂鸣器开关
  if(buttonState_touch == 1)
  {
   beef_on();
   delay(delay_time*10);
  }
  else 
   beef_off();
 
}



void beef_on()
{
  digitalWrite(beep, HIGH);
}

void beef_off()
{
  digitalWrite(beep, LOW); //关闭蜂鸣器
}



void Somke ()
{
  if(analogRead(Smoke) > somke_index)
 {
 beef_on();
 myservo2.write(window_open); //打开窗户
 analogWrite(5, 255); //设置 5 号引脚的 PWM 值
 delay(delay_time);
 }
 else
 {
 beef_off();
 analogWrite(5, 0); //设置 5 号引脚的 PWM 值
 }
 delay(delay_time);
}

//void Disp_ligth ()
//{
// TimeDisp[3] = analogRead(A0)/ 1 % 10;
// TimeDisp[2] = analogRead(A0)/ 10 % 10;
// TimeDisp[1] = analogRead(A0)/ 100 % 10;
// TimeDisp[0] = analogRead(A0)/ 1000 % 10;
// display.display(TimeDisp); //数码管显示 A0 模拟值
// //delay(delay_time);
//}

void IS ()
{
   
  if(analogRead(A0)>IS_scord)
 {
  myservo2.write(window_close); 
 }
 else
 {
  myservo2.write(window_open); 
 }
}


void pesonsense()
{
  int buttonState_pesonsense = digitalRead(pushButton_pesonsense); //读取该接口的输出状态
 delay(delay_time);
 if(buttonState_pesonsense == 1)
  {
    
      digitalWrite(LED, HIGH);
      myservo1.write(40); 
    
  }
 else 
  {
    
    digitalWrite(LED, LOW);
    
    myservo1.write(95); //控制舵机旋转到 0 度位置
//lcd.init(); // 初始化屏幕
 // 显示信息到 LCD 屏幕上
// lcd.backlight();
//  lcd.setCursor(1,0);
//  lcd.print(" Konwledge Is  ");
//  lcd.setCursor(1,1);
//  lcd.print("   Infinite     ");
//    delay(delay_time);
  }
}

void DHT ()
{
  
  float h = dht.readHumidity();
  // Read temperature as Celsius (the default)
  float t = dht.readTemperature();
  // Read temperature as Fahrenheit (isFahrenheit = true)
  float f = dht.readTemperature(true);

  // Check if any reads failed and exit early (to try again).
  if (isnan(h) || isnan(t) || isnan(f)) 
  {
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }
  

  // Compute heat index in Fahrenheit (the default)
  float hif = dht.computeHeatIndex(f, h);
  // Compute heat index in Celsius (isFahreheit = false)
  float hic = dht.computeHeatIndex(t, h, false);

  Serial.print(F("Humidity: "));
  Serial.print(h);
  Serial.print(F("%  Temperature: "));
  Serial.print(t);
  Serial.print(F("°C \r\n"));
//  Serial.print(f);
//  Serial.print(F("°F  Heat index: "));
//  Serial.print(hic);
//  Serial.print(F("°C "));
//  Serial.print(hif);
//  Serial.println(F("°F"));


 
  lcd.setCursor(1,0);
  
  if(h<40)
  {
   lcd.print("H: dry   ");
   lcd.print(h);
   lcd.print("% ");
  }
  if(h>=40 and h<60 )
  {
   lcd.print("H: mezzo ");
   lcd.print(h);
   lcd.print("% "); 
  }
  if(h>=60)
  {
   lcd.print("H: wet  ");
   lcd.print(h);
   lcd.print("% "); 
  }
  
  
  
  
  lcd.setCursor(1,1);
 
 if(t<25)
  {
   lcd.print("T: cool  ");
   lcd.print(t);
   lcd.print("C "); 
  }
  if(t>25 and t<30 )
  {
   lcd.print("T: mozze ");
   lcd.print(t);
   lcd.print("C "); 
  }
  if(t>=30)
  {
   lcd.print("T: hot   ");
   lcd.print(t);
   lcd.print("C "); 

  }


}


void IR_remove() {
  if (irrecv.decode(&results))
   {
    Serial.println(results.value, HEX);
    irrecv.resume();           // Receive the next value
  }
  
}

 void Fan(int val,int pin)
 {
   float t = dht.readTemperature();
   
   
    if(t>35 )
  {
    analogWrite(5, 225);
   
    
    
  }
  if(t>30 )
  {
    analogWrite(5, 200);
   
    
    
  }
  if(t>test_tempe )
  {
    analogWrite(5, 100);
   
    
    
  }
  else
  {
     analogWrite(5, 0);
  }
 }


void t1Callback() 
{
//    Disp_ligth();
}



 void loop() {
  runner.execute();
  ring();
  Somke();
  Fan(255,5);
  if(Serial.available())
  {
    mySerial.write(Serial.read());
  }
  

  if (analogRead(A2) > rain_scord)
  {
  Rain_f();
  }
  else
  {
  IS();
  }


  int buttonState_pesonsense = digitalRead(pushButton_pesonsense); //读取该接口的输出状态
  delay(delay_time);
  if(buttonState_pesonsense == 1)
  { 
//    Serial.println("111\n");
    sub_state=2;
      
    pesonsense();
    delay(delay_time);
  
//    Serial.println("222\n");

  }
  else{
    digitalWrite(LED, LOW);
    
    myservo1.write(95);
  }
  
    // Serial.print("=========================\n");
    
  




  int IRstat = digitalRead(IR);
  // Serial.println(IRstat); //串口打印输出信息
  delay(delay_time);
 
}
