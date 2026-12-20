import csv
import serial
from datetime import datetime

PORT = "/dev/cu.usbmodem101"   # your port from Tools -> Port
BAUD = 9600                     # same as Serial.begin()

ser = serial.Serial(PORT, BAUD, timeout=5)

with open("7seg_log.csv", "w", newline="") as f:
    writer = csv.writer(f)
    writer.writerow(["time", "digit"])
    print("Logging... Ctrl+C to stop")

    try:
        while True:
            line = ser.readline().decode("utf-8", errors="ignore").strip()

            if line.isdigit():                     # skip empty/broken lines
                time_now = datetime.now().strftime("%H:%M:%S")
                writer.writerow([time_now, line])
                f.flush()                          # save immediately
                print(time_now, "->", line)

    except KeyboardInterrupt:
        print("Stopped. Saved in 7seg_log.csv")
        ser.close()
