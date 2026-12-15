#ifndef ESP_AT_H
#define ESP_AT_H

#include <stdbool.h>
#include <stddef.h>

// Set up the USART6 receive interrupt (ESP-07). Returns 0 on success. 
int esp_at_init(void);

/*
  Send one AT command and wait for a reply.
 Returns  1 if the "ok" text was seen,
          -1 if the "bad" text was seen,
           0 on timeout.
  Pass NULL for ok or bad if you don't need that check.
 */
int esp_at_cmd(const char *cmd, const char *ok, const char *bad, int timeout_ms);

// Send raw bytes (after AT+CIPSEND) and wait for "SEND OK". 
bool esp_at_send_data(const char *data, size_t len);

// True if the text appeared in the reply to the last command. 
bool esp_at_contains(const char *text);

// Print the last reply to the console (line breaks shown as '|'). 
void esp_at_dump(void);

#endif
