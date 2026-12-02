import cv2

class CameraStream:

    def __init__(self, camera_index=0):

        self.cap = cv2.VideoCapture(camera_index)

        # Use MJPG if webcam supports it (faster on Raspberry Pi)
        self.cap.set(cv2.CAP_PROP_FOURCC, cv2.VideoWriter_fourcc(*'MJPG'))

        # Lower resolution = higher FPS
        self.cap.set(cv2.CAP_PROP_FRAME_WIDTH, 320)
        self.cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 240)

        # Camera Settings
        self.cap.set(cv2.CAP_PROP_FPS, 30)
        self.cap.set(cv2.CAP_PROP_BUFFERSIZE, 1)

        if not self.cap.isOpened():
            print("[ERROR] Camera Not Found")
        else:
            print("[INFO] USB Camera Started")

    def is_ready(self):
        return self.cap.isOpened()

    def get_frame(self):
        return self.cap.read()

    def release(self):
        if self.cap.isOpened():
            self.cap.release()
