#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

#define SERVO_BASE          0
#define SERVO_SHOULDER      1
#define SERVO_ELBOW         2
#define SERVO_WRIST_PITCH   3
#define SERVO_WRIST_ROLL    5  
#define SERVO_GRIPPER       4 

int currentPos[6] = {350, 260, 240, 350, 300, 100}; 

int homeBase = 350;        
int homeShoulder = 260;    
int homeElbow = 240;       
int homeWristPitch = 350;
int homeWristRoll = 300;

int gripperOpen = 100;   
int gripperClose = 490;  

void moveArmSmooth(int targetBase, int targetShoulder, int targetElbow, int targetWristPitch, int targetWristRoll, int speedDelay);
void homePosition();
void precisePickSequence(float x_cm, float y_cm);
void dropSequence(String wasteType);

void setup() {
  Serial.begin(115200); 
  pwm.begin();
  pwm.setPWMFreq(60);  
  
  pwm.setPWM(SERVO_GRIPPER, 0, gripperOpen); 
  delay(800);
  
  moveArmSmooth(homeBase, homeShoulder, homeElbow, homeWristPitch, homeWristRoll, 50);
  delay(1000);
  Serial.println("READY");
}

void loop() {
  if (Serial.available() > 0) {
    String data = Serial.readStringUntil('\n');
    data.trim();
    
    int firstComma = data.indexOf(',');
    int secondComma = data.indexOf(',', firstComma + 1);
    
    if (firstComma > 0 && secondComma > firstComma) {
      String wasteType = data.substring(0, firstComma);
      float targetX = data.substring(firstComma + 1, secondComma).toFloat();
      float targetY = data.substring(secondComma + 1).toFloat();

      precisePickSequence(targetX, targetY);
      dropSequence(wasteType);
      
      homePosition();
      delay(600);
      
      Serial.println("DONE"); 
      Serial.flush();
      while(Serial.available() > 0) { Serial.read(); delay(1); }
    }
  }
}

void precisePickSequence(float x_cm, float y_cm) {
  // 🎯 Coordinate to Pulse Mapping
  int calculatedBase = int(350 + (x_cm * 11.0)); 
  
  // 🚨 FIXED: Diving base angles adjusted (385 -> 300, 360 -> 290) to prevent table ramming.
  // Multiplier scale optimized from 5.0 to 3.5 for a controlled drop trajectory.
  int calculatedShoulder = int(300 + (y_cm * 3.5)); 
  int calculatedElbow = int(290 + (y_cm * 3.5));    

  // 🚨 ANTI-CRASH SOFT LIMITATION CONSTRAINTS
  // Locked maximum downward reach bounds tightly to save structural weight balance.
  calculatedBase = constrain(calculatedBase, 220, 480);
  calculatedShoulder = constrain(calculatedShoulder, 240, 360); // Strictly capped at 360 max down
  calculatedElbow = constrain(calculatedElbow, 220, 350);       // Strictly capped at 350 max down

  // STEP 1: Pehle sirf left-right ghum kar target par align ho jao (Safe height)
  moveArmSmooth(calculatedBase, homeShoulder, homeElbow, homeWristPitch, homeWristRoll, 35);
  delay(350);

  // STEP 2: Gripper ko open confirm karo
  pwm.setPWM(SERVO_GRIPPER, 0, gripperOpen); 
  delay(500); 

  // STEP 3: CALIBRATED DIVE - Shoulder aur Elbow soft boundaries ke sath jhukenge
  moveArmSmooth(calculatedBase, calculatedShoulder, calculatedElbow, 350, 300, 45); 
  delay(1000);

  // STEP 4: CLAMP IT - Secure grip lock
  pwm.setPWM(SERVO_GRIPPER, 0, gripperClose); 
  delay(1200); 

  // STEP 5: SAFE RETRACTION - Swing back to normal height before lateral movements
  moveArmSmooth(calculatedBase, homeShoulder, homeElbow, 350, 300, 40); 
  delay(600);
}

void moveArmSmooth(int targetBase, int targetShoulder, int targetElbow, int targetWristPitch, int targetWristRoll, int speedDelay) {
  int targetPos[5] = {targetBase, targetShoulder, targetElbow, targetWristPitch, targetWristRoll};
  int servoPins[5] = {SERVO_BASE, SERVO_SHOULDER, SERVO_ELBOW, SERVO_WRIST_PITCH, SERVO_WRIST_ROLL};
  
  bool moving = true;
  while (moving) {
    moving = false; 
    for (int i = 0; i < 5; i++) {
      if (currentPos[i] < targetPos[i]) { currentPos[i]++; pwm.setPWM(servoPins[i], 0, currentPos[i]); moving = true; } 
      else if (currentPos[i] > targetPos[i]) { currentPos[i]--; pwm.setPWM(servoPins[i], 0, currentPos[i]); moving = true; }
    }
    delay(speedDelay); 
  }
}

void homePosition() {
  moveArmSmooth(homeBase, homeShoulder, homeElbow, homeWristPitch, homeWristRoll, 40);
  pwm.setPWM(SERVO_GRIPPER, 0, gripperOpen); 
}

void dropSequence(String wasteType) {
  int dropBase = (wasteType == "E_WASTE") ? 460 : 240;                                             
  moveArmSmooth(dropBase, homeShoulder, homeElbow, 350, 300, 40); // Lifted lateral transitions to maintain balance
  delay(500);
  
  // Dynamic drop drop positioning
  moveArmSmooth(dropBase, 290, 260, 350, 300, 40);
  delay(500);
  pwm.setPWM(SERVO_GRIPPER, 0, gripperOpen); 
  delay(800);
}