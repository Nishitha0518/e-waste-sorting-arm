#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm(0x40);

// PCA9685 channels
#define M1 0   // Base rotation
#define M2 1   // Fixed motor
#define M3 2   // Arm down/up
#define M4 3   // Gripper
#define M5 4   // Fixed motor

// Movement settings
#define STEP_DELAY 40
#define ACTION_DELAY 2000

// Base positions
#define COMMON_BIN 530
#define SENSOR_BIN 420

#define BIN_1 310
#define BIN_2 200
#define BIN_3 90

// Arm positions
#define ARM_DOWN 250
#define ARM_UP   180

// Gripper positions
#define GRIPPER_OPEN   90
#define GRIPPER_CLOSED 200

// Current motor positions
int p1 = COMMON_BIN;
int p2 = 90;
int p3 = ARM_DOWN;
int p4 = GRIPPER_OPEN;
int p5 = 200;


// ================================================
// MOVE MOTOR SLOWLY
// ================================================

void moveMotor(int channel, int &current, int target)
{
  if (current < target)
  {
    for (int p = current; p <= target; p++)
    {
      pwm.setPWM(channel, 0, p);
      delay(STEP_DELAY);
    }
  }
  else if (current > target)
  {
    for (int p = current; p >= target; p--)
    {
      pwm.setPWM(channel, 0, p);
      delay(STEP_DELAY);
    }
  }

  current = target;
  delay(ACTION_DELAY);
}


// ================================================
// ARM AND GRIPPER FUNCTIONS
// ================================================

void moveArmDown()
{
  moveMotor(M3, p3, ARM_DOWN);
}

void liftArm()
{
  moveMotor(M3, p3, ARM_UP);
}

void openGripper()
{
  moveMotor(M4, p4, GRIPPER_OPEN);
}

void closeGripper()
{
  moveMotor(M4, p4, GRIPPER_CLOSED);
}


// ================================================
// PICK OBJECT
// ================================================

void pickObject()
{
  moveArmDown();
  closeGripper();
  liftArm();
}


// ================================================
// DROP OBJECT
// ================================================

void dropObject()
{
  moveArmDown();
  openGripper();
  liftArm();
}


// ================================================
// SENSOR BIN ACTION
// ================================================

void sensorBinAction()
{
  // Move arm down and release object
  moveArmDown();
  openGripper();

  // Lift arm after releasing
  liftArm();

  // Wait 10 seconds with arm lifted
  delay(10000);

  // Move down again and grip the object
  moveArmDown();
  closeGripper();

  // Lift the picked object
  liftArm();
}


// ================================================
// COMMON BIN TO SENSOR BIN
// ================================================

void moveToSensorBin()
{
  // Pick object at common bin
  pickObject();

  // Rotate to sensor bin
  moveMotor(M1, p1, SENSOR_BIN);

  // Perform revised sensor-bin sequence
  sensorBinAction();
}


// ================================================
// COMPLETE ONE SORTING PART
// ================================================

void sortingPart(int destination)
{
  // Common bin -> Sensor bin
  moveToSensorBin();

  // Rotate to destination bin
  moveMotor(M1, p1, destination);

  // Drop object at destination
  dropObject();

  // Return to common bin
  moveMotor(M1, p1, COMMON_BIN);
}


// ================================================
// SETUP
// ================================================

void setup()
{
  pwm.begin();
  pwm.setPWMFreq(50);

  delay(1000);

  // INITIAL POSITIONS
  pwm.setPWM(M1, 0, COMMON_BIN);
  pwm.setPWM(M2, 0, 90);
  pwm.setPWM(M3, 0, ARM_DOWN);
  pwm.setPWM(M4, 0, GRIPPER_OPEN);
  pwm.setPWM(M5, 0, 200);

  p1 = COMMON_BIN;
  p2 = 90;
  p3 = ARM_DOWN;
  p4 = GRIPPER_OPEN;
  p5 = 200;

  // Allow motors to settle
  delay(3000);

  // PART 1: DROP AT BIN 310
  sortingPart(BIN_1);

  // PART 2: DROP AT BIN 200
  sortingPart(BIN_2);

  // PART 3: DROP AT BIN 90
  sortingPart(BIN_3);
}


// ================================================
// LOOP
// ================================================

void loop()
{

}