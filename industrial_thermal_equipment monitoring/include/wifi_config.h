#ifndef WIFI_CONFIG_H
#define WIFI_CONFIG_H

// Your hotspot. The ESP-07 only works on 2.4 GHz. 
#define WIFI_SSID   "jyothi"
#define WIFI_PASS   "12345678"

/*
  The laptop running tools/lcd_monitor.py. With the laptop as the hotspot,
  this is the laptop's own hotspot address (often 10.42.0.1 on Ubuntu).
  Check it with:  ip -4 addr   (use the hotspot interface)
 */
#define LAPTOP_IP    "192.168.43.113"
#define LAPTOP_PORT  5000

#endif
