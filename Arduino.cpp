// 74HC595 control pins
const int dataPin  = 8;   // SER
const int latchPin = 11;  // RCLK
const int clockPin = 12;  // SRCLK

// TB6612 PWM pins (speed)
const int pwm_TB1A = 6;   // TB1 PWMA
const int pwm_TB1B = 9;   // TB1 PWMB
const int pwm_TB2A = 3;   // TB2 PWMA
const int pwm_TB2B = 5;   // TB2 PWMB

#define B_TB1_AIN2 7  // Q7
#define B_TB1_AIN1 6  // Q6
#define B_TB1_BIN1 4  // Q4
#define B_TB1_BIN2 3  // Q3

#define B_TB2_BIN2 2  // Q2
#define B_TB2_BIN1 5  // Q5
#define B_TB2_AIN1 1  // Q1
#define B_TB2_AIN2 0  // Q0

uint8_t shiftState = 0x00;

void writeShift(uint8_t v){
  shiftState = v;
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, shiftState);
  digitalWrite(latchPin, HIGH);
}

inline uint8_t readShift(){ return shiftState; }

void setDirPair(uint8_t bitIN1, uint8_t bitIN2, bool forward){
  uint8_t s = readShift();
  if(forward){
    s |=  (1 << bitIN1);
    s &= ~(1 << bitIN2);
  }else{
    s &= ~(1 << bitIN1);
    s |=  (1 << bitIN2);
  }
  
  Serial.println(String(shiftState));
  writeShift(s);
}

// High-level helpers per motor
void set_F1(bool forward, int speed)
{
    analogWrite(pwm_TB1A, speed);
    setDirPair(B_TB1_AIN1, B_TB1_AIN2, forward); 
}

void set_F2(bool forward, int speed)
{ 
    analogWrite(pwm_TB1B, speed);
    setDirPair(B_TB1_BIN1, B_TB1_BIN2, forward); 
}

void set_B1(bool forward, int speed)
{ 
    analogWrite(pwm_TB2A, speed);
    setDirPair(B_TB2_AIN1, B_TB2_AIN2, forward); 
}

void set_B2(bool forward, int speed)
{ 
    analogWrite(pwm_TB2B, speed);
    setDirPair(B_TB2_BIN1, B_TB2_BIN2, forward); 
}





void setup(){
  Serial.begin(115200);
  pinMode(dataPin, OUTPUT);
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);

  pinMode(pwm_TB1A, OUTPUT);
  pinMode(pwm_TB1B, OUTPUT);
  pinMode(pwm_TB2A, OUTPUT);
  pinMode(pwm_TB2B, OUTPUT);

  writeShift(0x00);
}

void loop() {
  int testSpeed = 200; // Lower speed for testing
  int testDelay = 10000;

  // // --- Individual Motor Tests ---
  // Serial.println("Testing F1 Forward");
  // set_F1(true, testSpeed);
  // delay(testDelay);
  // set_F1(false, 0); // stop
  // delay(500);

  // Serial.println("Testing F1 Reverse");
  // set_F1(false, testSpeed);
  // delay(testDelay);
  // set_F1(false, 0); 
  // delay(1000);

  // Serial.println("Testing F2 Forward");
  // set_F2(true, testSpeed);
  // delay(testDelay);
  // set_F2(false, 0);
  // delay(500);

  // Serial.println("Testing F2 Reverse");
  // set_F2(false, testSpeed);
  // delay(testDelay);
  // set_F2(false, 0);
  // delay(1000);

  // Serial.println("Testing B1 Forward");
  // set_B1(true, testSpeed);
  // delay(testDelay);
  // set_B1(false, 0);
  // delay(500);

  // Serial.println("Testing B1 Reverse");
  // set_B1(false, testSpeed);
  // delay(testDelay);
  // set_B1(false, 0);
  // delay(1000);

  // Serial.println("Testing B2 Forward");
  // set_B2(true, testSpeed);
  // delay(testDelay);
  // set_B2(false, 0);
  // delay(500);

  // Serial.println("Testing B2 Reverse");
  // set_B2(false, testSpeed);
  // delay(testDelay);
  // set_B2(false, 0);
  // delay(1000);

  // // --- Basic Movements ---
  // Serial.println("Moving Forward");
  // set_F1(true, testSpeed);
  // set_F2(true, testSpeed);
  // set_B1(true, testSpeed);
  // set_B2(true, testSpeed);
  // delay(testDelay);

  // Serial.println("Moving Backward");
  // set_F1(false, testSpeed);
  // set_F2(false, testSpeed);
  // set_B1(false, testSpeed);
  // set_B2(false, testSpeed);
  // delay(testDelay);

  Serial.println("Turning Left");
  set_F1(true, 180);
  set_F2(false, 255);
  set_B1(true, 255);
  set_B2(false, 180);
  delay(testDelay);

  Serial.println("Turning Right");
  set_F1(false, 255);
  set_F2(true, 180);
  set_B1(false, 180);
  set_B2(true, 255);
  delay(testDelay);

  Serial.println("Stopping");
  set_F1(false, 0);
  set_F2(false, 0);
  set_B1(false, 0);
  set_B2(false, 0);
  delay(5000);

  Serial.println("Test cycle complete\n");
}