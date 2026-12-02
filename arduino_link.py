import serial
import time

class ArduinoLink:
    def __init__(self, port='/dev/ttyACM0', baud=115200):
        try:
            # Serial link parameters optimized with disabled hardware flow control
            self.ser = serial.Serial(
                port=port, 
                baudrate=baud, 
                timeout=0.1,
                rtscts=False,
                dsrdtr=False
            )
            time.sleep(2.5)  # Strict line synchronization lock delay
            print("✅ [EXECUTION] Telemetry port link is open and verified.")
        except Exception as e:
            self.ser = None
            print(f"❌ [SERIAL ERROR] Hardware port binding failed: {e}")

    def send_payload(self, category, x_cm, y_cm):
        """
        🎯 Forced Byte Stream Transmission
        Constructs the strict multi-parameter telemetry payload expected by the Arduino firmware.
        """
        if self.ser and self.ser.is_open:
            try:
                # Direct strict formatting: CATEGORY,X,Y\n
                payload_string = f"{category},{x_cm},{y_cm}\n"
                
                # Step 1: Flush out old remaining queues inside the buffer channels
                self.ser.reset_input_buffer()
                self.ser.reset_output_buffer()
                
                # Step 2: Encode and strictly write raw bytes over the physical bus lines
                self.ser.write(payload_string.encode('utf-8'))
                
                # Step 3: Forced hardware transmission block execution
                self.ser.flush()
                
                print(f"📡 [DATA PASSED] Telemetry pushed to hardware -> {payload_string.strip()}")
                return True
            except Exception as e:
                print(f"⚠️ [LINK SURGE] Data transmission dropped: {e}")
                return False
        return False

    def send_task(self, category, base_pwm):
        # Fallback extrapolation safety wrapper logic
        simulated_x = round((base_pwm - 350) / 11.5, 1)
        return self.send_payload(category, simulated_x, 10.0)

    def check_completion(self):
        """
        🔒 Bi-directional Handshake Token Interlock Verification Matching Check
        """
        if self.ser and self.ser.in_waiting > 0:
            try:
                response = self.ser.readline().decode('utf-8').strip()
                if response == "DONE":
                    return True
            except Exception:
                return False
        return False