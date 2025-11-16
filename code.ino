// IR sensor pins
#define LEFT_IR   A4
#define RIGHT_IR  A5

// Motor pins for L293D
// Left side motors (Front + Rear)
#define LF_IN1 2
#define LF_IN2 3
#define LR_IN1 4
#define LR_IN2 5

// Right side motors (Front + Rear)
#define RF_IN1 6
#define RF_IN2 7
#define RR_IN1 8
#define RR_IN2 9

void setup() {
  pinMode(LEFT_IR, INPUT);
  pinMode(RIGHT_IR, INPUT);

  // Motor driver pins
  pinMode(LF_IN1, OUTPUT);
  pinMode(LF_IN2, OUTPUT);
  pinMode(LR_IN1, OUTPUT);
  pinMode(LR_IN2, OUTPUT);

  pinMode(RF_IN1, OUTPUT);
  pinMode(RF_IN2, OUTPUT);
  pinMode(RR_IN1, OUTPUT);
  pinMode(RR_IN2, OUTPUT);

  Serial.begin(9600);
}

//----------------------------
// Motor control functions
//----------------------------
void forward() {
  // Left motors forward
  digitalWrite(LF_IN1, HIGH);
  digitalWrite(LF_IN2, LOW);
  digitalWrite(LR_IN1, HIGH);
  digitalWrite(LR_IN2, LOW);

  // Right motors forward
  digitalWrite(RF_IN1, HIGH);
  digitalWrite(RF_IN2, LOW);
  digitalWrite(RR_IN1, HIGH);
  digitalWrite(RR_IN2, LOW);
}

void stopMotors() {
  digitalWrite(LF_IN1, LOW);
  digitalWrite(LF_IN2, LOW);
  digitalWrite(LR_IN1, LOW);
  digitalWrite(LR_IN2, LOW);
  digitalWrite(RF_IN1, LOW);
  digitalWrite(RF_IN2, LOW);
  digitalWrite(RR_IN1, LOW);
  digitalWrite(RR_IN2, LOW);
}

void turnLeft() {
  // Left motors stop
  digitalWrite(LF_IN1, LOW);
  digitalWrite(LF_IN2, LOW);
  digitalWrite(LR_IN1, LOW);
  digitalWrite(LR_IN2, LOW);

  // Right motors forward
  digitalWrite(RF_IN1, HIGH);
  digitalWrite(RF_IN2, LOW);
  digitalWrite(RR_IN1, HIGH);
  digitalWrite(RR_IN2, LOW);
}

void turnRight() {
  // Right motors stop
  digitalWrite(RF_IN1, LOW);
  digitalWrite(RF_IN2, LOW);
  digitalWrite(RR_IN1, LOW);
  digitalWrite(RR_IN2, LOW);

  // Left motors forward
  digitalWrite(LF_IN1, HIGH);
  digitalWrite(LF_IN2, LOW);
  digitalWrite(LR_IN1, HIGH);
  digitalWrite(LR_IN2, LOW);
}

//----------------------------
// Main Loop
//----------------------------
void loop() {
  int L = digitalRead(LEFT_IR);   // 0 = black, 1 = white (check your sensor)
  int R = digitalRead(RIGHT_IR);

  Serial.print("L = "); Serial.print(L);
  Serial.print("  R = "); Serial.println(R);

  // BLACK = line
  // WHITE = floor

  if (L == 0 && R == 0) {
    forward(); // both sensors on line → go straight
  }
  else if (L == 0 && R == 1) {
    turnLeft(); // left sees line → correct left
  }
  else if (L == 1 && R == 0) {
    turnRight(); // right sees line → correct right
  }
  else {
    stopMotors(); // both white → junction or lost
  }
}
