#!/usr/bin/env python3
"""Set the board's clock (DS1307) over the USB-serial link on USART2.

Usage:
    python3 tools/set_time.py                          # this computer's time
    python3 tools/set_time.py "2026-12-14 17:20:00"    # a time you type
    python3 tools/set_time.py /dev/ttyUSB1 ...         # choose the port

Requires pyserial:  pip install pyserial
"""
import datetime
import sys
import time

import serial

PORT = "/dev/ttyUSB0"
BAUD = 115200

args = sys.argv[1:]
if args and args[0].startswith("/dev/"):
    PORT = args.pop(0)

if args:
    try:
        when = datetime.datetime.strptime(" ".join(args), "%Y-%m-%d %H:%M:%S")
    except ValueError:
        sys.exit('Time must look like "2026-12-14 17:20:00"')
else:
    when = datetime.datetime.now()

line = "SETTIME " + when.strftime("%Y-%m-%d %H:%M:%S") + "\r\n"

with serial.Serial(PORT, BAUD, timeout=1) as port:
    time.sleep(0.5)
    port.reset_input_buffer()
    port.write(line.encode())
    print("Sent", line.strip())

    # The board also prints status lines, so read until its RTC reply.
    deadline = time.time() + 5
    while time.time() < deadline:
        text = port.readline().decode(errors="replace").strip()
        if text.startswith("RTC:"):
            print("Board:", text)
            break
    else:
        print("No RTC reply. Check the port, the wiring and the board power.")
