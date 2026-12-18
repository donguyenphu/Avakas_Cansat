import sys
import serial
import csv
from datetime import datetime
from pathlib import Path
import os

PORT = "COM9"
BAUD_RATE = 115200

PREFIX_CAPACITOR = Path("./capacitor/")
PREFIX_NO_CAPACITOR = Path("./no_capacitor/")
OUTPUT_FILE_NO_CAPACITOR = "nRF24L01_no_capacitor"
OUTPUT_FILE_CAPACITOR = "nRF24L01_capacitor"
TAIL = ".csv"

count = 0

if len(sys.argv) > 1:
    state = sys.argv[1]
else:
    raise ValueError("Please provide the state of capacitor (Eg: python log_data.py 0)")

if state == 0:
    folder_path = Path("./no_capacitor")
    count = sum(1 for f in folder_path.iterdir() if f.is_file())
    final_path = PREFIX_NO_CAPACITOR / (OUTPUT_FILE_NO_CAPACITOR + f"_{(count + 1)}" + TAIL)
else:
    folder_path = Path("./capacitor")
    count = sum(1 for f in folder_path.iterdir() if f.is_file())
    final_path = PREFIX_CAPACITOR / (OUTPUT_FILE_CAPACITOR + f"_{(count + 1)}" + TAIL)


with serial.Serial(PORT, BAUD_RATE, timeout = 1) as ser:
    import time
    time.sleep(2)

    print(f"Recording data to {OUTPUT_FILE_NO_CAPACITOR}")
    print("Press Ctrl+C to stop.")


    try:
        with open(
            final_path, "w", newline = "", encoding = "utf-8"
        ) as file:
            writer = csv.writer(file)

            while True:
                line = ser.readline().decode(
                    "utf-8", errors = "replace"
                ).strip()

                if not line:
                    continue

                row = next(csv.reader([line]))
                writer.writerow(row)

                # save immediately
                file.flush()

                print(line)

    except KeyboardInterrupt:
        print("\nRecording Stopped")
