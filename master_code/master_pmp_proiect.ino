#include <Wire.h>
#include <SoftwareSerial.h>

SoftwareSerial BTSerial(10,11);//rx, tx

const int mpu_addr = 0x68;
int16_t accX, accY, accZ;

char currentCommand = 'S';
char lastCommand = 'S';
unsigned long lastSendTime = 0;

const int threshold_angle = 20; 

void setup() {
  Serial.begin(38400);
  BTSerial.begin(9600);
  Wire.begin();

  pinMode(LED_BUILTIN, OUTPUT);

  delay (1000);

  Wire.beginTransmission(mpu_addr);
  Wire.write(0x6B); //trezim mpu
  Wire.write(0);
  Wire.endTransmission(true);

  delay(100);

}

void loop() {
  readMPU();

  int roll = atan2(-accX, accZ) * 180.0 / PI; //stanga dreapta
  int pitch = atan2(accY, accZ) * 180.0 / PI; // fata spate

  roll = constrain(roll, 0, 100);
  pitch = constrain(pitch, 0, 100);

  currentCommand = determineCommand(roll, pitch);

  //trimite comanda daca s-a schimbat sau la fiecare 200ms
  unsigned long currentTime = millis();
  if (currentCommand != lastCommand || (currentTime - lastSendTime > 200)) {
    BTSerial.write(currentCommand);
    lastCommand = currentCommand;
    lastSendTime = currentTime;

    // Afișează status
    Serial.print("Roll: ");
    Serial.print(roll);
    Serial.print(" | Pitch: ");
    Serial.print(pitch);
    Serial.print(" -> [");
    printCommand(currentCommand);
    Serial.println("]");

    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));

  }
  
  delay(50);
}

void readMPU() {
   // Citește 6 bytes începând de la registrul 0x3B 
  Wire.beginTransmission(mpu_addr);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(mpu_addr, 6, true);

  //citire accelerometru (6 bytes)
  accX = Wire.read() << 8 | Wire.read();
  accY = Wire.read() << 8 | Wire.read();
  accZ = Wire.read() << 8 | Wire.read();
  
}

char determineCommand(int roll, int pitch){
  //verificare daca este in zona centrala => stop
  if(abs(pitch) < threshold_angle && abs(roll) < threshold_angle){
    return 'S';
  }

  if(pitch < -threshold_angle){
    return 'F'; // forward => inclinat in jos
  }
   if(pitch > threshold_angle){
    return 'B'; // backward => inclinat in sus
  }

   if(roll < -threshold_angle){
    return 'R'; // right
  }
  if(roll > threshold_angle){
    return 'L'; // left
  }

  return 'S'; //default

}

void printCommand(char cmd) {
  switch(cmd) {
    case 'F': Serial.print("FORWARD"); break;
    case 'B': Serial.print("BACKWARD"); break;
    case 'L': Serial.print("LEFT"); break;
    case 'R': Serial.print("RIGHT"); break;
    case 'S': Serial.print("STOP"); break;
    default: Serial.print("UNKNOWN"); break;
  }
}