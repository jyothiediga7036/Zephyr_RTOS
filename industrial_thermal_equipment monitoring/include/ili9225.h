#ifndef ILI9225_H
#define ILI9225_H

#include <stdint.h>  // it provides the integer data types with fixed sizes 

//RGB565 colours 
#define ILI9225_BLACK    0x0000U
#define ILI9225_WHITE    0xFFFFU
#define ILI9225_RED      0xF800U
#define ILI9225_GREEN    0x07E0U
#define ILI9225_BLUE     0x001FU
#define ILI9225_YELLOW   0xFFE0U  // red+green
#define ILI9225_CYAN     0x07FFU  // green+blue

// Init and generic drawing 
void ili9225_init(void);
void ili9225_clear(uint16_t color);

// Draw one 5x7 character (a-z, A-Z, 0-9, space and : . - % / = _ )
void ili9225_draw_char(uint16_t x, uint16_t y, char c, uint8_t scale, uint16_t fg, uint16_t bg);

//Draw a string; returns the x position after the last character. 
uint16_t ili9225_draw_text(uint16_t x, uint16_t y, const char *text, uint8_t scale, uint16_t fg, uint16_t bg);

/* Demo screens */
void ili9225_show_hello(void);
void ili9225_show_alphabet(void);       /* prints a-z and A-Z and 0-9 */

/* Application screen */
void ili9225_show_coal_label(void);
void ili9225_show_coal_value(uint16_t value);

void ili9225_show_temp_label(void);
void ili9225_show_temp_value(uint16_t value);

void ili9225_show_time(uint8_t hour, uint8_t minute, uint8_t second);
void ili9225_show_state(const char *text);

#endif /* ILI9225_H */
