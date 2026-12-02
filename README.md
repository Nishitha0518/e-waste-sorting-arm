# Smart Waste Management Machine with Multi-Object Segregation

A robotic arm that finds waste objects with a camera, classifies them as e-waste or non-e-waste using YOLOv8, and places them in the matching bin.

Group project, Department of Electronics Engineering, IIT (BHU) Varanasi.

## How it works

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
| `main.py` | Main loop: camera, detection, display and arm control |
| `ai_engine.py` | YOLOv8 detection, classification and pixel-to-cm conversion |
| `arduino_link.py` | Serial communication with the Arduino |
| `camera_stream.py` | Camera helper class (not currently used by `main.py`) |
| `arduino_servo/arduino_servo.ino` | Arduino firmware for the arm |

## Hardware

- Raspberry Pi and USB camera
- Arduino Uno
- PCA9685 16-channel PWM servo driver
- 6-DOF robotic arm with six DS3115 servos

| PCA9685 channel | Joint | Home PWM |
|---|---|---|
| 0 | Base | 350 |
| 1 | Shoulder | 260 |
| 2 | Elbow | 240 |
| 3 | Wrist pitch | 350 |
| 4 | Gripper | 100 (open), 490 (closed) |
| 5 | Wrist roll | 300 |

## Setup

**Arduino:** install the *Adafruit PWM Servo Driver* library in the Arduino IDE, then upload `arduino_servo/arduino_servo.ino`.

**Raspberry Pi:**

```bash
pip install ultralytics opencv-python pyserial
python main.py
```

Press `q` in the video window to quit. If the Arduino is not on `/dev/ttyACM0`, change the port in `main.py`.

**Calibration:** `PPCM` (pixels per centimetre) in `ai_engine.py` is 15.0. Recalibrate it if the camera height changes.

## Scope of this code

- It uses the standard `yolov8n.pt` model. Cell phones, laptops, keyboards, mice and remotes count as e-waste; every other detected object counts as non-e-waste. The project's custom-trained model is not included.
- It sorts into two bins. The full project design also uses an inductive metal sensor and a moisture sensor to separate e-waste, dry waste and wet waste; that sensor code is not included.

## Limitations

- Accuracy depends on lighting, object overlap and orientation.
- Positioning assumes a fixed camera and a flat workspace.
