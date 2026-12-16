// --- PIN CONFIGURATION (UNCHANGED) ---
const int enA = 9;  
const int IN1 = 8;  
const int IN2 = 7;  
const int IN3 = 6;  
const int IN4 = 5;  
const int enB = 3;  

#define SERVO_PIN 2    
#define IR_RIGHT  4    
#define TRIG      11   
#define ECHO      12   
#define IR_LEFT   10   

// --- ADJUSTED THRESHOLDS ---
#define STOP_DISTANCE 25  // Car stops if a front obstacle gets closer than 25cm

const int CAR_SPEED = 180; 

// High-torque manual servo driver routine (Avoids Pin 9 conflict)
void moveServo(int angle) {
  long pulseWidth = map(angle, 0, 180, 500, 2500);
  for (int i = 0; i < 15; i++) { 
    digitalWrite(SERVO_PIN, HIGH);
    delayMicroseconds(pulseWidth); 
    digitalWrite(SERVO_PIN, LOW);
    delay(20); 
  }
}

long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  
  long duration = pulseIn(ECHO, HIGH, 12000); 
  if (duration == 0) return 999; 
  return duration * 0.034 / 2;
}

// ------ DIRECTION FUNCTIONS ------

void forward() {
  analogWrite(enA, CAR_SPEED); analogWrite(enB, CAR_SPEED);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH); 
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH); 
}

void turnRight() {
  analogWrite(enA, CAR_SPEED); analogWrite(enB, CAR_SPEED);
  digitalWrite(IN1, LOW);   digitalWrite(IN2, HIGH);   
  digitalWrite(IN3, HIGH);  digitalWrite(IN4, LOW);  
}

void turnLeft() {
  analogWrite(enA, CAR_SPEED); analogWrite(enB, CAR_SPEED);
  digitalWrite(IN1, HIGH);  digitalWrite(IN2, LOW);   
  digitalWrite(IN3, LOW);   digitalWrite(IN4, HIGH);  
}

void stopCar() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  analogWrite(enA, 0); analogWrite(enB, 0);
}

void setup() {
  Serial.begin(9600);
  
  pinMode(enA, OUTPUT); pinMode(enB, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  
  pinMode(SERVO_PIN, OUTPUT);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  pinMode(IR_RIGHT, INPUT); pinMode(IR_LEFT, INPUT);
  
  moveServo(90); // Center at boot
  stopCar();     
  delay(500); 
}

void loop() {
  long distance = getDistance();
  int irRight = digitalRead(IR_RIGHT);
  int irLeft = digitalRead(IR_LEFT);

  // IR sensors read LOW (0) when they detect an obstacle/hand nearby
  bool obstacleOnRight = (irRight == LOW);
  bool obstacleOnLeft = (irLeft == LOW);

  Serial.print("Dist: "); Serial.print(distance);
  Serial.print(" cm | R_IR: "); Serial.print(irRight);
  Serial.print(" | L_IR: "); Serial.println(irLeft);

  // --- LOGIC ROUTINE ---

  // 1. FRONT BLOCK: Stop immediately if something is right ahead
  if (distance <= STOP_DISTANCE && distance > 1) {
    Serial.println("Action -> Front Blocked! Stopping.");
    moveServo(90);
    stopCar();
  } 
  
  // 2. RIGHT BLOCK: Detects right -> Turn LEFT to escape
  else if (obstacleOnRight && !obstacleOnLeft) {
    Serial.println("Action -> Obstacle Right! Turning Left");
    moveServo(130); // Look left toward the escape route
    turnLeft();      
  } 
  
  // 3. LEFT BLOCK: Detects left -> Turn RIGHT to escape
  else if (obstacleOnLeft && !obstacleOnRight) {
    Serial.println("Action -> Obstacle Left! Turning Right");
    moveServo(50);  // Look right toward the escape route
    turnRight();     
  } 
  
  // 4. DEFAULT: Move forward if everything is clear
  else {
    Serial.println("Action -> Path Clear: Moving Forward");
    moveServo(90);
    forward();
  }
  
  delay(20); 
}