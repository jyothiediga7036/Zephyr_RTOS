#!/usr/bin/env python3
"""Receive the LCD data from the board over WiFi and save it to lcd_log.txt.

Run on the laptop (the hotspot host), then power the board:
    python3 tools/lcd_monitor.py [port]
Each line is stamped with the laptop's time when it arrives.
"""
import datetime
import socket
import sys

PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 5000
OUT = "lcd_log.txt"

srv = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
srv.bind(("0.0.0.0", PORT))
srv.listen(1)
print(f"Listening on port {PORT}. Waiting for the board...", flush=True)

with open(OUT, "a") as log:
    while True:
        conn, addr = srv.accept()
        print(f"Board connected from {addr[0]}", flush=True)
        buf = b""
        try:
            while True:
                data = conn.recv(256)
                if not data:
                    break
                buf += data
                while b"\n" in buf:
                    line, buf = buf.split(b"\n", 1)
                    text = line.decode(errors="replace").strip()
                    if not text:
                        continue
                    stamp = datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")
                    msg = f"{stamp}  {text}"
                    print(msg, flush=True)
                    log.write(msg + "\n")
                    log.flush()
        finally:
            conn.close()
            print("Board disconnected", flush=True)
