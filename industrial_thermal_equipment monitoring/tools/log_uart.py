#!/usr/bin/env python3
"""Save the board's LOG lines to a text file on the PC.

The board prints a LOG line only in warn / critical:
  LOG 2026-12-10 11:02:15 temp=650 coal=70 state=warn
  LOG 2026-12-10 11:03:01 temp=700 coal=70 state=warn
  LOG 2026-12-10 11:03:40 temp=820 coal=70 state=critical

Usage:
  pip install pyserial
  python3 tools/log_uart.py /dev/ttyUSB0            # LOG lines only
  python3 tools/log_uart.py /dev/ttyUSB0 --all      # every line
  python3 tools/log_uart.py COM5 -o my_log.txt

On start it sets the board's RTC to this PC's current time (use --no-sync to skip).
All lines are shown on screen; the log file is appended to.
"""
import argparse
import time
import datetime
import serial

ap = argparse.ArgumentParser()
ap.add_argument("port")
ap.add_argument("-b", "--baud", type=int, default=115200)
ap.add_argument("-o", "--out", default="events.txt")
ap.add_argument("--no-sync", action="store_true", help="do not set the board RTC from the PC time")
ap.add_argument("--all", action="store_true", help="log every line, not only LOG")
args = ap.parse_args()

with serial.Serial(args.port, args.baud, timeout=1) as port, \
        open(args.out, "a", buffering=1) as log:
    if not args.no_sync:
        # Send the PC's current time to the board's RTC, one character at a
        # time (the board reads the UART by polling, so go slowly).
        cmd = "SETTIME " + datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S") + "\n"
        for ch in cmd:
            port.write(ch.encode())
            port.flush()
            time.sleep(0.01)
        print("Sent " + cmd.strip())
    print(f"Listening on {args.port} at {args.baud}, logging to {args.out}")
    while True:
        line = port.readline().decode(errors="replace").strip()
        if not line:
            continue
        print(line)
        if args.all or line.startswith("LOG"):
            log.write(line + "\n")
