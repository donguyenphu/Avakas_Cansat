import sys
import serial
import csv
from datetime import datetime
from pathlib import Path
import os

PORT = "COM9"
BAUD_RATE = 115200

"""
    2 main testing categories for with and without capacitor
    - Close range testing: Fixed range for testing the connection of 2 nRF24L01 (folder named "capacitor" and "no_capacitor")
    - Real range testing: Starting from close range and gradually move to the set distance (folder named "range_capacitor" and "range_no_capacitor")
"""

PREFIX_RANGE_CAPACITOR = Path("./testing/range_capacitor/")
PREFIX_RANGE_NO_CAPACITOR = Path("./testing/range_no_capacitor")
PREFIX_CAPACITOR = Path("./testing/capacitor/")
PREFIX_NO_CAPACITOR = Path("./testing/no_capacitor/")

OUTPUT_FILE_RANGE_CAPACITOR = "nRF24L01_range_capacitor"
OUTPUT_FILE_RANGE_NO_CAPACITOR = "nRF24L01_range_no_capacitor"
OUTPUT_FILE_CAPACITOR = "nRF24L01_capacitor"
OUTPUT_FILE_NO_CAPACITOR = "nRF24L01_no_capacitor"
TAIL = ".csv"

count = 0
folder_path = ""
final_path = ""
state = 0
logging_file = ""


if len(sys.argv) > 1:
    state = sys.argv[1]
else:
    raise ValueError("Please provide the state of capacitor (Eg: python log_data.py 0)")

if state == "0":
    logging_file = "nRF24L01_no_capacitor"
    folder_path = PREFIX_NO_CAPACITOR
    count = sum(1 for f in folder_path.iterdir() if f.is_file())
    final_path = folder_path / (OUTPUT_FILE_NO_CAPACITOR + f"_{(count + 1)}" + TAIL)
    
elif state == "1":
    logging_file = "nRF24L01_capacitor"
    folder_path = PREFIX_CAPACITOR
    count = sum(1 for f in folder_path.iterdir() if f.is_file())
    final_path = folder_path / (OUTPUT_FILE_CAPACITOR + f"_{(count + 1)}" + TAIL)

elif state == "2":
    logging_file = "nRF24L01_range_no_capacitor"
    folder_path = PREFIX_RANGE_NO_CAPACITOR
    count = sum(1 for f in folder_path.iterdir() if f.is_file())
    final_path = folder_path / (OUTPUT_FILE_RANGE_NO_CAPACITOR + f"_{(count + 1)}" + TAIL)

elif state == "3":
    logging_file = "nRF24L01_range_capacitor"
    folder_path = PREFIX_RANGE_CAPACITOR
    count = sum(1 for f in folder_path.iterdir() if f.is_file())
    final_path = folder_path / (OUTPUT_FILE_RANGE_CAPACITOR + f"_{(count + 1)}" + TAIL)


print(state, final_path)

with serial.Serial(PORT, BAUD_RATE, timeout = 1) as ser:
    import time
    time.sleep(2)

    print(f"Recording data to {logging_file}")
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
