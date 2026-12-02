import cv2
from ultralytics import YOLO

class AIEngine:
    def __init__(self, model_name='yolov8n.pt'):
        self.model = YOLO(model_name)
        
        # 📌 (0,0) Origin Calibration (640x480 center)
        self.ORIGIN_X = 320  
        self.ORIGIN_Y = 240  
        self.PPCM = 15.0  # Pixels Per Centimeter
        
        self.E_WASTE_CLASSES = ['cell phone', 'laptop', 'keyboard', 'mouse', 'remote']

    def process_frame(self, frame):
        # conf=0.22 kiya taaki multiple targets ek sath frame me capture ho sakein
        results = self.model(frame, stream=True, verbose=False, imgsz=320, conf=0.22)
        detected_items = []

        # Reference Axes Draw
        cv2.line(frame, (self.ORIGIN_X, 0), (self.ORIGIN_X, 480), (255, 255, 0), 1)
        cv2.line(frame, (0, self.ORIGIN_Y), (640, self.ORIGIN_Y), (255, 255, 0), 1)
        cv2.circle(frame, (self.ORIGIN_X, self.ORIGIN_Y), 6, (0, 0, 255), -1)

        for r in results:
            for box in r.boxes:
                class_id = int(box.cls[0])
                obj_name = self.model.names[class_id].lower()
                x1, y1, x2, y2 = map(int, box.xyxy[0])

                # Centroid calculation
                cx = int((x1 + x2) / 2)
                cy = int((y1 + y2) / 2)

                # Centimeter spatial mapping
                local_x_cm = round((cx - self.ORIGIN_X) / self.PPCM, 1)
                local_y_cm = round((self.ORIGIN_Y - cy) / self.PPCM, 1)

                if obj_name in self.E_WASTE_CLASSES:
                    category = "E_WASTE"
                else:
                    category = "NON_E_WASTE"

                base_pwm = int(350 + (cx - self.ORIGIN_X) * 0.75)

                detected_items.append({
                    "category": category,
                    "base_pwm": base_pwm,
                    "name": obj_name,
                    "box": (x1, y1, x2, y2),
                    "center": (cx, cy),
                    "local_coords": (local_x_cm, local_y_cm),
                    "priority": 1 if category == "E_WASTE" else 2
                })
                
        return detected_items