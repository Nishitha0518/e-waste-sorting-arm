import cv2
import time
from ai_engine import AIEngine
from arduino_link import ArduinoLink

def main():
    print("=====================================================================")
    print("⚙️ Booting Multi-Object Localization Framework (Central Coordinator)...")
    print("=====================================================================")
    
    # Decoupled Layers Core Invocations
    ai = AIEngine()
    bridge = ArduinoLink(port='/dev/ttyACM0', baud=115200)
    
    cap = cv2.VideoCapture(0)
    cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
    cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)
    cap.set(cv2.CAP_PROP_BUFFERSIZE, 1)

    time.sleep(2)
    is_arm_busy = False

    while cap.isOpened():
        ret, frame = cap.read()
        if not ret:
            break

        display_frame = frame.copy()
        
        # Pull processed list arrays directly from Layer 2 (ai_engine.py)
        items = ai.process_frame(display_frame)

        # 🚨 LIVE MULTI-OBJECT BOUNDING BOX DRAWING ENGINE
        if items:
            for item in items:
                x1, y1, x2, y2 = item['box']
                cx, cy = item['center']
                lx, ly = item['local_coords']  # Match key parameter mapping
                
                # E-Waste: Green Box, General Waste: Red Box
                color = (0, 255, 0) if item['category'] == "E_WASTE" else (0, 0, 255)
                
                # Draw strict bounding box around every item
                cv2.rectangle(display_frame, (x1, y1), (x2, y2), color, 2)
                cv2.circle(display_frame, (cx, cy), 4, (255, 255, 255), -1)
                
                # Label content printing live on each box
                cv2.putText(display_frame, f"{item['name'].upper()} ({item['category']})", (x1, y1 - 22),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.45, color, 2)
                cv2.putText(display_frame, f"X: {lx}cm, Y: {ly}cm", (x1, y1 - 6),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.4, (255, 255, 255), 1)

        # Communication Task Routing Logic (Layer 3 Interlock link)
        if not is_arm_busy and items:
            # Sort items to pick highest priority or closest one first
            items.sort(key=lambda x: x['priority'])
            target = items[0]
            
            print(f"\n📢 [LOCALIZED ARRAY LOG] Found {len(items)} items on table!")
            for idx, itm in enumerate(items):
                print(f" -> Item {idx+1}: {itm['name'].upper()} | Location -> X: {itm['local_coords'][0]}cm, Y: {itm['local_coords'][1]}cm")

            # Fire payload directly to Layer 3 Execution Engine
            bridge.send_payload(target['category'], target['local_coords'][0], target['local_coords'][1])
            is_arm_busy = True
            print("🔒 [PIPELINE LOCKED] Processing sorting loop. Awaiting DONE handshake...")
            
        elif is_arm_busy:
            if bridge.check_completion():
                print("🔓 [PIPELINE UNLOCKED] Handshake complete. Flashing buffer lines.")
                is_arm_busy = False

        cv2.imshow("Multi-Object Spatial Localization Engine", display_frame)
        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    cap.release()
    cv2.destroyAllWindows()

if __name__ == "__main__":
    main()
