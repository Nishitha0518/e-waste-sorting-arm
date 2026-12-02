# Smart Waste Management Machine with Multi-Object Segregation

A robotic arm that finds waste objects with a camera, classifies them as e-waste or non-e-waste using YOLOv8, and places them in the matching bin.

Group project, Department of Electronics Engineering, IIT (BHU) Varanasi.

## Photos

**Complete setup:** arm, overhead camera, and the wet, dry, e-waste and sensor bins

<img src="images/setup-side-view.jpeg" alt="Robotic arm on a lab table with an overhead camera and four labelled bins" width="48%"> <img src="images/setup-top-view.jpeg" alt="Top view of the Raspberry Pi, Arduino boards, robotic arm, sensors and bins" width="48%">

**Sensor bin:** metal (inductive proximity) and moisture sensors

<img src="images/sensor-bin.jpeg" alt="Sensor bin holding the metal and moisture sensors, with the arm and bins behind it" width="70%">

**Pick-and-place test with crumpled paper**

<img src="images/arm-approach.jpeg" alt="Open gripper above a ball of crumpled paper" width="32%"> <img src="images/arm-grip.jpeg" alt="Gripper closed around the paper ball" width="32%"> <img src="images/arm-lift.jpeg" alt="Arm holding the paper ball above the table" width="32%">

<img src="images/arm-top-view.jpeg" alt="Arm seen from above with the PCA9685 servo driver and Arduino Uno" width="48%">

## Main sketch: arm movement

`btp_arm_movement/btp_arm_movement.ino` is the main Arduino sketch. It runs on the Arduino alone, without the Raspberry Pi or `main.py`. It starts as soon as the board powers up and runs once:

1. Pick an object from the common bin.
2. Place it in the sensor bin, wait 10 seconds, and pick it up again.
3. Drop it in a destination bin and return to the common bin.
4. Repeat for the second and third destination bins.

The positions and bin order are fixed in the sketch. It does not read the camera or the sensors, and it does not respond to `main.py`.

**Check the wiring before uploading.** This sketch uses a different channel layout from `arduino_servo.ino`, and 50 Hz instead of 60 Hz:

| PCA9685 channel | Use in this sketch | PWM values |
|---|---|---|
| 0 | Base rotation | 530 (common), 420 (sensor), 310, 200, 90 (destinations) |
| 1 | Held fixed | 90 |
| 2 | Arm down/up | 250 (down), 180 (up) |
| 3 | Gripper | 90 (open), 200 (closed) |
| 4 | Held fixed | 200 |

## Camera-based sorting

This mode uses `main.py` with `arduino_servo/arduino_servo.ino` instead of the main sketch.

1. A camera above the workspace captures 640x480 frames.
2. A Raspberry Pi runs YOLOv8 and finds each object's centre.
3. The pixel position is converted to centimetres from the image centre (320, 240).
4. The Pi sends `CATEGORY,X,Y` to the Arduino over USB serial at 115200 baud.
5. The Arduino moves the arm through a PCA9685 servo driver: align, pick, lift, drop, return home.
6. The Arduino replies `DONE` and the next object is handled.

E-waste is picked before other objects.

## Files

| File | Purpose |
|---|---|
| `btp_arm_movement/btp_arm_movement.ino` | **Main Arduino sketch:** moves objects from the common bin to the sensor bin, then to three destination bins |
| `main.py` | Main loop: camera, detection, display and arm control |
| `ai_engine.py` | YOLOv8 detection, classification and pixel-to-cm conversion |
| `arduino_link.py` | Serial communication with the Arduino |
| `camera_stream.py` | Camera helper class (not currently used by `main.py`) |
| `arduino_servo/arduino_servo.ino` | Alternative Arduino sketch, needed for camera-based sorting with `main.py` |

## Hardware

- Raspberry Pi and USB camera
- Arduino Uno
- PCA9685 16-channel PWM servo driver
- 6-DOF robotic arm with six DS3115 servos

Channels for `arduino_servo.ino` (the main sketch has its own table above):

| PCA9685 channel | Joint | Home PWM |
|---|---|---|
| 0 | Base | 350 |
| 1 | Shoulder | 260 |
| 2 | Elbow | 240 |
| 3 | Wrist pitch | 350 |
| 4 | Gripper | 100 (open), 490 (closed) |
| 5 | Wrist roll | 300 |

## Setup

**Arduino:** install the *Adafruit PWM Servo Driver* library in the Arduino IDE, then upload `btp_arm_movement/btp_arm_movement.ino`. The arm starts moving as soon as the sketch runs, so keep clear of it. For camera-based sorting, upload `arduino_servo/arduino_servo.ino` instead.

**Raspberry Pi (camera-based sorting only):**

```bash
pip install ultralytics opencv-python pyserial
python main.py
```

Press `q` in the video window to quit. If the Arduino is not on `/dev/ttyACM0`, change the port in `main.py`.

**Calibration:** `PPCM` (pixels per centimetre) in `ai_engine.py` is 15.0. Recalibrate it if the camera height changes.

## Scope of this code

- It uses the standard `yolov8n.pt` model. Cell phones, laptops, keyboards, mice and remotes count as e-waste; every other detected object counts as non-e-waste. The project's custom-trained model is not included.
- `main.py` with `arduino_servo.ino` sorts into two bins. The full project design also uses an inductive metal sensor and a moisture sensor to separate e-waste, dry waste and wet waste; that sensor code is not included.

## Limitations

- Accuracy depends on lighting, object overlap and orientation.
- Positioning assumes a fixed camera and a flat workspace.
