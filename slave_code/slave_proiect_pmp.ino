#include <SoftwareSerial.h>

SoftwareSerial BTSerial(10,11); //rx, tx

const int motor_left_back = 5; //in1
const int motor_left_forward = 6; //in2
const int motor_right_forward = 3; //in3
const int motor_right_back = 9; //in4

char command = 'S';
char lastCommand = 'S';
unsigned long lastCommadTime = 0;

const int speed_normal = 255; // viteza maxima pentru inainte/inapoi
const int speed_turn = 150; //viteza pentru viraj

void setup() {
  pinMode(motor_left_back, OUTPUT);
  pinMode(motor_left_forward, OUTPUT);
  pinMode(motor_right_forward, OUTPUT);
  pinMode(motor_right_back, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);

  stopMotors();

  Serial.begin(38400);
  BTSerial.begin(9600);

  delay(1000);
}

void loop() {
  if(BTSerial.available()){
    command = BTSerial.read();
    lastCommadTime = millis();

    digitalWrite(LED_BUILTIN, HIGH);

    //executa comanda
    switch(command){
      case 'F' :
        moveForward();
        break;

      case 'B' :
        moveBackward();
        break;

      case 'R':
        turnRight();
        break;
      
      case 'L' :
        turnLeft();
        break;
      
      case 'S' :
        stopMotors();
        break;
      
      default :
        Serial.print("Necunoscut (ASCII : ");
        Serial.print((int)command);
        Serial.print(")");
        stopMotors();
        break;
    }

    lastCommand = command;
    delay(10);
    digitalWrite(LED_BUILTIN, LOW);
  }

  if(millis() - lastCommadTime > 1500 && lastCommand != 'S'){
      Serial.println(F("[AUTO_STOP] 1.5 sec fara comanda"));
      stopMotors();
      lastCommand = 's';
  }
}

void moveForward(){
  digitalWrite(motor_left_back, LOW);
  digitalWrite(motor_left_forward, HIGH);
  digitalWrite(motor_right_forward, LOW); //high
  digitalWrite(motor_right_back, HIGH); //low
}

void moveBackward(){
  digitalWrite(motor_left_back, HIGH);
  digitalWrite(motor_left_forward, LOW);
  digitalWrite(motor_right_forward, HIGH); //low
  digitalWrite(motor_right_back, LOW); //high
}

void turnRight(){
  digitalWrite(motor_left_back, LOW);
  analogWrite(motor_left_forward, speed_turn);
  analogWrite(motor_right_forward, speed_turn);
  digitalWrite(motor_right_back, LOW);
}

void turnLeft(){
  analogWrite(motor_left_back, speed_turn);
  digitalWrite(motor_left_forward, LOW);
  digitalWrite(motor_right_forward, LOW);
  analogWrite(motor_right_back, speed_turn);
}

void stopMotors(){
  digitalWrite(motor_left_back, LOW);
  digitalWrite(motor_left_forward, LOW);
  digitalWrite(motor_right_forward, LOW);
  digitalWrite(motor_right_back, LOW);
}