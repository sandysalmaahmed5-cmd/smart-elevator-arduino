// ========================================
//        ELEVATOR PROJECT - FINAL DELAY CALIBRATION
// ========================================
//
// 7-Segment مع IC 7447
// BCD Pins = A,B,C,D
//
// IR LOW = الكابينة عند الدور (الحساسات في منتصف الأدوار)
//
// Motor:
// UP   -> pin 10 (PWM)
// DOWN -> pin 11 (PWM)
//
// ========================================

// ========================================
// 7-Segment BCD Pins -> 7447
// ========================================
const int A_PIN = 2;
const int B_PIN = 3;
const int C_PIN = 4;
const int D_PIN = 5;

// ========================================
// IR Sensors (مكانها في منتصف كل دور بالظبط)
// ========================================
const int IR1 = 6;
const int IR2 = 7;
const int IR3 = 8;

// ========================================
// Push Buttons
// ========================================
const int BTN1 = 12;
const int BTN2 = 13;
const int BTN3 = 9;

// ========================================
// Motor PWM Pins
// ========================================
const int MOTOR_UP   = 10;
const int MOTOR_DOWN = 11;

// ========================================
// سرعة الموتور
// ========================================
int motorSpeed = 80;

// ========================================
// الدور الحالي والهدف
// ========================================
int currentFloor = 1;
int targetFloor  = 0;

// متغير لمراقبة اتجاه الحركة الأخير لقراءة التوقف الصحيح
bool wasGoingUp = false; 

// ========================================
// عرض الرقم على 7447
// ========================================
void showFloor(int floor) {

  switch (floor) {

    case 1:
      digitalWrite(D_PIN, HIGH);
      digitalWrite(C_PIN, LOW);
      digitalWrite(B_PIN, LOW);
      digitalWrite(A_PIN, LOW);
      break;

    case 2:
      digitalWrite(D_PIN, LOW);
      digitalWrite(C_PIN, LOW);
      digitalWrite(B_PIN, LOW);
      digitalWrite(A_PIN, HIGH);
      break;

    case 3:
      digitalWrite(D_PIN, LOW);
      digitalWrite(C_PIN, HIGH);
      digitalWrite(B_PIN, HIGH);
      digitalWrite(A_PIN, HIGH);
      break;

    default:
      digitalWrite(A_PIN, HIGH);
      digitalWrite(B_PIN, HIGH);
      digitalWrite(C_PIN, HIGH);
      digitalWrite(D_PIN, HIGH);
      break;
  }
}

// ========================================
// MOTOR FUNCTIONS
// ========================================
void motorUp() {
  analogWrite(MOTOR_UP, motorSpeed);
  analogWrite(MOTOR_DOWN, 0);
  wasGoingUp = true;
}

void motorDown() {
  analogWrite(MOTOR_UP, 0);
  analogWrite(MOTOR_DOWN, motorSpeed);
  wasGoingUp = false;
}

void motorStop() {
  analogWrite(MOTOR_UP, 0);
  analogWrite(MOTOR_DOWN, 0);
}

// ========================================
// قراءة الـ IR
// ========================================
int readIR() {

  if (digitalRead(IR1) == LOW) return 1;

  if (digitalRead(IR2) == LOW) return 2;

  if (digitalRead(IR3) == LOW) return 3;

  return 0;
}

// ========================================
void setup() {

  // ====================================
  // 7Segment Pins
  // ====================================
  pinMode(A_PIN, OUTPUT);
  pinMode(B_PIN, OUTPUT);
  pinMode(C_PIN, OUTPUT);
  pinMode(D_PIN, OUTPUT);

  // ====================================
  // IR
  // ====================================
  pinMode(IR1, INPUT_PULLUP);
  pinMode(IR2, INPUT_PULLUP);
  pinMode(IR3, INPUT_PULLUP);

  // ====================================
  // Buttons
  // ====================================
  pinMode(BTN1, INPUT_PULLUP);
  pinMode(BTN2, INPUT_PULLUP);
  pinMode(BTN3, INPUT_PULLUP);

  // ====================================
  // Motor
  // ====================================
  pinMode(MOTOR_UP, OUTPUT);
  pinMode(MOTOR_DOWN, OUTPUT);

  motorStop();

  // ====================================
  // بداية التشغيل
  // ====================================
  showFloor(1);

  Serial.begin(9600);
  Serial.println("=== Elevator Ready ===");
}

// ========================================
void loop() {

  // ====================================
  // قراءة الأزرار
  // ====================================

  if (digitalRead(BTN1) == LOW) {
    targetFloor = 1;
    Serial.println("Target -> Floor 1");
    delay(200);
  }

  if (digitalRead(BTN2) == LOW) {
    targetFloor = 2;
    Serial.println("Target -> Floor 2");
    delay(200);
  }

  if (digitalRead(BTN3) == LOW) {
    targetFloor = 3;
    Serial.println("Target -> Floor 3");
    delay(200);
  }

  // ====================================
  // قراءة مكان الكابينة
  // ====================================

  int floorReading = readIR();

  if (floorReading != 0) {
    currentFloor = floorReading;
    showFloor(currentFloor);
  }

  // ====================================
  // التحكم في الحركة والتوقف المخصص لكل دور
  // ====================================

  if (targetFloor != 0) {

    // ===== طالع =====
    if (currentFloor < targetFloor) {
      motorUp();
      Serial.print("Going UP -> ");
      Serial.println(targetFloor);
    }

    // ===== نازل =====
    else if (currentFloor > targetFloor) {
      motorDown();
      Serial.print("Going DOWN -> ");
      Serial.println(targetFloor);
    }

    // ===== وصل بالظبط للدور الهدف =====
    else if (currentFloor == targetFloor) {
      
      // هيكل تحكم منفصل لكل دور بناءً على اتجاه الحركة لمعايرة دقيقة
      if (targetFloor == 1) {
        // الأسانسير نازل للدور الأول
        delay(500);  // عدلي هذه القيمة لتظبيط الدور الأول بالظبط
      }
      else if (targetFloor == 2) {
        // الدور الثاني (القيم اللي ظبطت معاكي)
        if (wasGoingUp == false) { 
          delay(500);   // نازل للدور الثاني
        } else {
          delay(1200);  // طالع للدور الثاني
        }
      }
      else if (targetFloor == 3) {
        // الأسانسير طالع للدور الثالث
        delay(1800); // عدلي هذه القيمة لتظبيط الدور الثالث بالظبط
      }

      motorStop();

      Serial.print("Stopped at Floor ");
      Serial.println(currentFloor);

      targetFloor = 0;
    }
  }

  // ====================================
  // مفيش طلب
  // ====================================
  else {
    motorStop();
  }

  delay(30); 
}
