/* ILI9225 176x220 LCD driver, Zephyr version.
  The LCD is on SPI1. Pins are set in app.overlay:
   PA5 = SCK (SPI1)        PA7 = MOSI (SPI1)      MISO is not used
   PA4 = CS  (GPIO, active low)
   PB0 = D/C (GPIO)        PB1 = RESET (GPIO, active low)
 */
#include "ili9225.h"

#include <errno.h> //it provide the standerd error codes 
#include <stdbool.h>  // it provide the boolean data types 
#include <stddef.h> //it provide definations such has size_t , NULL
#include <stdint.h> // it provide the integer data types with fixed sizes 

#include <zephyr/device.h>  // it provide the zephyr devices (peripherals  usart, gpio, i2c etc..)
#include <zephyr/devicetree.h>  // it provide the device tree macros 
#include <zephyr/drivers/gpio.h> //gpio apis 
#include <zephyr/drivers/spi.h> // it provide the spi apis 
#include <zephyr/kernel.h>  // provides the zephyr kernel apis 

#define LCD_WIDTH       176U   // horizontal pixel 
#define LCD_HEIGHT      220U    // vertical pixel 

#define GLYPH_W         5U    // each character is 5 pixel width
#define GLYPH_H         7U    // each character is 7 pixel high 
#define SCALE_MAX       8U  //how much bigger we want to display a character on the LCD.

#define LCD_SPI_NODE    DT_NODELABEL(spi1)  // device tree macro to identify the label

#if !DT_NODE_HAS_STATUS(LCD_SPI_NODE, okay) // check the node status 
#error "SPI1 is not enabled in the devicetree (check app.overlay)"   // check compile time not runtime
#endif


static const struct device *const lcd_spi = DEVICE_DT_GET(LCD_SPI_NODE);
/* LCD control pins. The GPIO controllers come from the board labels gpioa and
 * gpiob (the overlay uses the same labels). Pin numbers and polarity are set
 * here, the same pins as the register-level version:
 *   D/C = PB0 (active high), RESET = PB1 (active high), CS = PA4 (active low).
 */
struct lcd_pin {
    const struct device *port;
    uint8_t pin;
    bool active_low;
};

static const struct lcd_pin lcd_dc  = { DEVICE_DT_GET(DT_NODELABEL(gpiob)), 0U, false };
static const struct lcd_pin lcd_rst = { DEVICE_DT_GET(DT_NODELABEL(gpiob)), 1U, false };
static const struct lcd_pin lcd_cs  = { DEVICE_DT_GET(DT_NODELABEL(gpioa)), 4U, true };

/* Configure the pin as output at a logical level (active_low is applied). */
static int lcd_pin_init(const struct lcd_pin *p, int logical)
{
    int physical = logical ^ (p->active_low ? 1 : 0);

    return gpio_pin_configure(p->port, p->pin,
                              physical ? GPIO_OUTPUT_HIGH : GPIO_OUTPUT_LOW);
}

/* Set a logical level (active_low is applied). */
static int lcd_pin_set(const struct lcd_pin *p, int logical)
{
    return gpio_pin_set_raw(p->port, p->pin,
                            logical ^ (p->active_low ? 1 : 0));
}

static const struct spi_config lcd_spi_cfg = {
    .frequency = 1000000U,
    .operation = SPI_OP_MODE_MASTER | SPI_WORD_SET(8) | SPI_TRANSFER_MSB,
    .slave = 0,
};

static bool lcd_ready;


static const uint8_t font_digit[10][GLYPH_W] = {
    {0x3E, 0x51, 0x49, 0x45, 0x3E},   // 0 
    {0x00, 0x42, 0x7F, 0x40, 0x00},   // 1 
    {0x42, 0x61, 0x51, 0x49, 0x46},   // 2 
    {0x21, 0x41, 0x45, 0x4B, 0x31},   // 3 
    {0x18, 0x14, 0x12, 0x7F, 0x10},   // 4 
    {0x27, 0x45, 0x45, 0x45, 0x39},   // 5 
    {0x3C, 0x4A, 0x49, 0x49, 0x30},   // 6 
    {0x01, 0x71, 0x09, 0x05, 0x03},   // 7 
    {0x36, 0x49, 0x49, 0x49, 0x36},   // 8 
    {0x06, 0x49, 0x49, 0x29, 0x1E}    // 9 
};

// Upper case A..Z
static const uint8_t font_upper[26][GLYPH_W] = {
    {0x7E, 0x11, 0x11, 0x11, 0x7E},   // A 
    {0x7F, 0x49, 0x49, 0x49, 0x36},   //B 
    {0x3E, 0x41, 0x41, 0x41, 0x22},   //C
    {0x7F, 0x41, 0x41, 0x22, 0x1C},   // D 
    {0x7F, 0x49, 0x49, 0x49, 0x41},   // E 
    {0x7F, 0x09, 0x09, 0x09, 0x01},   // F 
    {0x3E, 0x41, 0x49, 0x49, 0x7A},   // G 
    {0x7F, 0x08, 0x08, 0x08, 0x7F},   // H 
    {0x00, 0x41, 0x7F, 0x41, 0x00},   // I 
    {0x20, 0x40, 0x41, 0x3F, 0x01},   // J 
    {0x7F, 0x08, 0x14, 0x22, 0x41},   // K 
    {0x7F, 0x40, 0x40, 0x40, 0x40},   // L 
    {0x7F, 0x02, 0x0C, 0x02, 0x7F},   // M 
    {0x7F, 0x04, 0x08, 0x10, 0x7F},   // N 
    {0x3E, 0x41, 0x41, 0x41, 0x3E},   // O 
    {0x7F, 0x09, 0x09, 0x09, 0x06},   // P 
    {0x3E, 0x41, 0x51, 0x21, 0x5E},   // Q 
    {0x7F, 0x09, 0x19, 0x29, 0x46},   // R 
    {0x46, 0x49, 0x49, 0x49, 0x31},   // S 
    {0x01, 0x01, 0x7F, 0x01, 0x01},   // T 
    {0x3F, 0x40, 0x40, 0x40, 0x3F},   // U 
    {0x1F, 0x20, 0x40, 0x20, 0x1F},   // V 
    {0x3F, 0x40, 0x38, 0x40, 0x3F},   // W 
    {0x63, 0x14, 0x08, 0x14, 0x63},   // X 
    {0x07, 0x08, 0x70, 0x08, 0x07},   // Y 
    {0x61, 0x51, 0x49, 0x45, 0x43}    // Z 
};

//Lower case a..z 
static const uint8_t font_lower[26][GLYPH_W] = {
    {0x20, 0x54, 0x54, 0x54, 0x78},   // a 
    {0x7F, 0x48, 0x44, 0x44, 0x38},   // b 
    {0x38, 0x44, 0x44, 0x44, 0x20},   // c 
    {0x38, 0x44, 0x44, 0x48, 0x7F},   // d 
    {0x38, 0x54, 0x54, 0x54, 0x18},   // e 
    {0x08, 0x7E, 0x09, 0x01, 0x02},   // f 
    {0x08, 0x14, 0x54, 0x54, 0x3C},   // g 
    {0x7F, 0x08, 0x04, 0x04, 0x78},   // h 
    {0x00, 0x44, 0x7D, 0x40, 0x00},   // i 
    {0x20, 0x40, 0x44, 0x3D, 0x00},   // j 
    {0x7F, 0x10, 0x28, 0x44, 0x00},   // k 
    {0x00, 0x41, 0x7F, 0x40, 0x00},   // l 
    {0x7C, 0x04, 0x18, 0x04, 0x78},   // m 
    {0x7C, 0x08, 0x04, 0x04, 0x78},   // n 
    {0x38, 0x44, 0x44, 0x44, 0x38},   // o 
    {0x7C, 0x14, 0x14, 0x14, 0x08},   // p 
    {0x08, 0x14, 0x14, 0x18, 0x7C},   // q 
    {0x7C, 0x08, 0x04, 0x04, 0x08},   // r 
    {0x48, 0x54, 0x54, 0x54, 0x20},   // s 
    {0x04, 0x3F, 0x44, 0x40, 0x20},   // t 
    {0x3C, 0x40, 0x40, 0x20, 0x7C},   // u 
    {0x1C, 0x20, 0x40, 0x20, 0x1C},   // v 
    {0x3C, 0x40, 0x30, 0x40, 0x3C},   // w 
    {0x44, 0x28, 0x10, 0x28, 0x44},   // x 
    {0x0C, 0x50, 0x50, 0x50, 0x3C},   // y 
    {0x44, 0x64, 0x54, 0x4C, 0x44}    // z 
};

static const uint8_t font_blank[GLYPH_W]   = {0x00, 0x00, 0x00, 0x00, 0x00};
static const uint8_t font_colon[GLYPH_W]   = {0x00, 0x36, 0x36, 0x00, 0x00};
static const uint8_t font_dot[GLYPH_W]     = {0x00, 0x60, 0x60, 0x00, 0x00};
static const uint8_t font_dash[GLYPH_W]    = {0x08, 0x08, 0x08, 0x08, 0x08};
static const uint8_t font_percent[GLYPH_W] = {0x63, 0x13, 0x08, 0x64, 0x63};
static const uint8_t font_slash[GLYPH_W]   = {0x20, 0x10, 0x08, 0x04, 0x02};
static const uint8_t font_equal[GLYPH_W]   = {0x14, 0x14, 0x14, 0x14, 0x14};
static const uint8_t font_under[GLYPH_W]   = {0x40, 0x40, 0x40, 0x40, 0x40};

static const uint8_t *glyph_for_char(char c)
{
    if ((c >= 'a') && (c <= 'z')) {
        return font_lower[c - 'a'];
    }
    if ((c >= 'A') && (c <= 'Z')) {
        return font_upper[c - 'A'];
    }
    if ((c >= '0') && (c <= '9')) {
        return font_digit[c - '0'];
    }

    switch (c) {
    case ':': return font_colon;
    case '.': return font_dot;
    case '-': return font_dash;
    case '%': return font_percent;
    case '/': return font_slash;
    case '=': return font_equal;
    case '_': return font_under;
    default:  return font_blank;       //space and anything unknown 
    }
}

/* CS is active low: logical 1 pulls the LCD select line low. */
static void lcd_cs_assert(void)
{
    (void)lcd_pin_set(&lcd_cs, 1);
}

static void lcd_cs_release(void)
{
    (void)lcd_pin_set(&lcd_cs, 0);
}

static int lcd_spi_send(const uint8_t *data, size_t len)
{
    struct spi_buf buf = {
        .buf = (void *)data,
        .len = len,
    };
    const struct spi_buf_set tx = {
        .buffers = &buf,
        .count = 1U,
    };

    return spi_write(lcd_spi, &lcd_spi_cfg, &tx);
}

/* D/C low = command or register index, high = register or pixel data. */
static int lcd_set_dc(bool data_mode)
{
    return lcd_pin_set(&lcd_dc, data_mode ? 1 : 0);
}

/* Send one 16-bit value, MSB first. The caller asserts CS. */
static int lcd_send_u16(bool data_mode, uint16_t value)
{
    uint8_t bytes[2] = {
        (uint8_t)(value >> 8),
        (uint8_t)(value & 0x00FFU),
    };
    int ret = lcd_set_dc(data_mode);

    if (ret != 0) {
        return ret;
    }

    return lcd_spi_send(bytes, sizeof(bytes));
}

static int lcd_write_register(uint16_t reg, uint16_t data)
{
    int ret;

    lcd_cs_assert();
    ret = lcd_send_u16(false, reg);
    if (ret == 0) {
        ret = lcd_send_u16(true, data);
    }
    lcd_cs_release();

    return ret;
}

/* Set the address window and the GRAM pointer. */
static int lcd_set_window(uint16_t x, uint16_t y,uint16_t width, uint16_t height)
{
    int ret;

    /* HEA, HSA, VEA, VSA, then GRAM X and Y. */
    ret = lcd_write_register(0x0036, (uint16_t)(x + width - 1U));
    if (ret == 0) {
        ret = lcd_write_register(0x0037, x);
    }
    if (ret == 0) {
        ret = lcd_write_register(0x0038, (uint16_t)(y + height - 1U));
    }
    if (ret == 0) {
        ret = lcd_write_register(0x0039, y);
    }
    if (ret == 0) {
        ret = lcd_write_register(0x0020, x);
    }
    if (ret == 0) {
        ret = lcd_write_register(0x0021, y);
    }

    return ret;
}

/* Start a GRAM write. The caller has asserted CS and set the window. */
static int lcd_gram_start(void)
{
    int ret = lcd_send_u16(false, 0x0022U);

    if (ret == 0) {
        ret = lcd_set_dc(true);
    }

    return ret;
}

static int lcd_fill_rect(uint16_t x, uint16_t y,uint16_t width, uint16_t height, uint16_t color)
{
    uint8_t row_buf[LCD_WIDTH * 2U];
    int ret;

    if (!lcd_ready) {
        return -ENODEV;
    }
    if ((width == 0U) || (height == 0U) ||
        (x >= LCD_WIDTH) || (y >= LCD_HEIGHT)) {
        return -EINVAL;
    }

    if (((uint32_t)x + width) > LCD_WIDTH) {
        width = (uint16_t)(LCD_WIDTH - x);
    }
    if (((uint32_t)y + height) > LCD_HEIGHT) {
        height = (uint16_t)(LCD_HEIGHT - y);
    }

    for (uint16_t col = 0U; col < width; col++) {
        row_buf[(uint32_t)col * 2U]      = (uint8_t)(color >> 8);
        row_buf[(uint32_t)col * 2U + 1U] = (uint8_t)(color & 0x00FFU);
    }

    ret = lcd_set_window(x, y, width, height);
    if (ret != 0) {
        return ret;
    }

    /* CS stays low for the whole pixel stream. */
    lcd_cs_assert();
    ret = lcd_gram_start();
    for (uint16_t row = 0U; (ret == 0) && (row < height); row++) {
        ret = lcd_spi_send(row_buf, (size_t)width * 2U);
    }
    lcd_cs_release();

    return ret;
}

static void ili9225_fill_rect(uint16_t x, uint16_t y,
                              uint16_t width, uint16_t height,
                              uint16_t color)
{
    (void)lcd_fill_rect(x, y, width, height, color);
}

/* ------------------------------------------------------------------ */
/* Characters and text                                                 */
/* ------------------------------------------------------------------ */

void ili9225_draw_char(uint16_t x, uint16_t y, char c,
                       uint8_t scale, uint16_t fg, uint16_t bg)
{
    const uint8_t *glyph = glyph_for_char(c);
    uint8_t  row_buf[GLYPH_W * SCALE_MAX * 2U];
    uint16_t glyph_width;
    uint16_t glyph_height;
    int ret;

    if (!lcd_ready || (scale == 0U) || (scale > SCALE_MAX)) {
        return;
    }

    glyph_width  = (uint16_t)(GLYPH_W * scale);
    glyph_height = (uint16_t)(GLYPH_H * scale);

    if ((x >= LCD_WIDTH) || (y >= LCD_HEIGHT) ||
        (((uint32_t)x + glyph_width)  > LCD_WIDTH) ||
        (((uint32_t)y + glyph_height) > LCD_HEIGHT)) {
        return;
    }

    ret = lcd_set_window(x, y, glyph_width, glyph_height);
    if (ret != 0) {
        return;
    }

    lcd_cs_assert();
    ret = lcd_gram_start();
    for (uint16_t row = 0U; (ret == 0) && (row < glyph_height); row++) {
        uint16_t glyph_row = (uint16_t)(row / scale);

        for (uint16_t col = 0U; col < glyph_width; col++) {
            uint16_t glyph_col = (uint16_t)(col / scale);
            uint16_t color = ((glyph[glyph_col] & (1U << glyph_row)) != 0U) ? fg : bg;

            row_buf[(uint32_t)col * 2U]      = (uint8_t)(color >> 8);
            row_buf[(uint32_t)col * 2U + 1U] = (uint8_t)(color & 0x00FFU);
        }

        ret = lcd_spi_send(row_buf, (size_t)glyph_width * 2U);
    }
    lcd_cs_release();
}

uint16_t ili9225_draw_text(uint16_t x, uint16_t y, const char *text,
                           uint8_t scale, uint16_t fg, uint16_t bg)
{
    if (text == NULL) {
        return x;
    }

    while (*text != '\0') {
        ili9225_draw_char(x, y, *text, scale, fg, bg);
        x = (uint16_t)(x + ((GLYPH_W + 1U) * scale));     /* 5 columns + 1 gap */
        text++;
    }

    return x;
}

void ili9225_clear(uint16_t color)
{
    ili9225_fill_rect(0U, 0U, LCD_WIDTH, LCD_HEIGHT, color);
}

struct lcd_init_step {
    uint16_t reg;
    uint16_t data;
    uint16_t delay_ms;
};

static const struct lcd_init_step lcd_init_steps[] = {
    {0x0010U, 0x0000U,  0U}, {0x0011U, 0x0000U,  0U}, {0x0012U, 0x0000U,  0U},{0x0013U, 0x0000U,  0U}, {0x0014U, 0x0000U, 40U}, {0x0011U, 0x0018U,  0U}, {0x0012U, 0x6121U,  0U}, {0x0013U, 0x006FU,  0U},{0x0014U, 0x495FU,  0U}, {0x0010U, 0x0800U, 10U}, {0x0011U, 0x103BU, 50U},{0x0001U, 0x011CU,  0U}, {0x0002U, 0x0100U,  0U}, {0x0003U, 0x1030U,  0U},{0x0007U, 0x0000U,  0U}, {0x0008U, 0x0808U,  0U}, {0x000BU, 0x1100U,  0U},{0x000CU, 0x0000U,  0U}, {0x000FU, 0x0D01U,  0U}, {0x0007U, 0x0012U, 50U},{0x0007U, 0x1017U,  0U},
};

void ili9225_init(void)
{
    int ret;

    lcd_ready = false;

    if (!device_is_ready(lcd_spi) || !device_is_ready(lcd_dc.port) ||!device_is_ready(lcd_rst.port) || !device_is_ready(lcd_cs.port)) {
        return;
    }

    //D/C low (command), CS deselected, RESET released (high). on success gpio_pin_config return 0; 
    if ((lcd_pin_init(&lcd_dc, 0) != 0) ||(lcd_pin_init(&lcd_cs, 0) != 0) |(lcd_pin_init(&lcd_rst, 1) != 0))
     {
        return;
    }

    // Hardware reset: high, low, high. Same timing as before. 
    (void)lcd_pin_set(&lcd_rst, 1);
    k_msleep(10);
    (void)lcd_pin_set(&lcd_rst, 0);
    k_msleep(50);
    (void)lcd_pin_set(&lcd_rst, 1);
    k_msleep(120);

    for (size_t i = 0U; i < sizeof(lcd_init_steps) / sizeof(lcd_init_steps[0]); i++)
     {
        ret = lcd_write_register(lcd_init_steps[i].reg, lcd_init_steps[i].data);
        if (ret != 0) {
            return;
        }
        if (lcd_init_steps[i].delay_ms != 0U) {
            k_msleep(lcd_init_steps[i].delay_ms);
        }
    }

    lcd_ready = true;
}

/* ------------------------------------------------------------------ */
/* Demo screens                                                        */
/* ------------------------------------------------------------------ */

void ili9225_show_hello(void)
{
    ili9225_clear(ILI9225_BLACK);
    ili9225_draw_text(20U, 95U, "HELLO", 4U, ILI9225_WHITE, ILI9225_BLACK);
}

void ili9225_show_alphabet(void)
{
    /* scale 2: 12 pixels per character -> 14 characters per line. */
    ili9225_clear(ILI9225_BLACK);

    ili9225_draw_text(4U,  10U, "abcdefghijklm", 2U, ILI9225_WHITE,  ILI9225_BLACK);
    ili9225_draw_text(4U,  30U, "nopqrstuvwxyz", 2U, ILI9225_WHITE,  ILI9225_BLACK);

    ili9225_draw_text(4U,  60U, "ABCDEFGHIJKLM", 2U, ILI9225_YELLOW, ILI9225_BLACK);
    ili9225_draw_text(4U,  80U, "NOPQRSTUVWXYZ", 2U, ILI9225_YELLOW, ILI9225_BLACK);

    ili9225_draw_text(4U, 110U, "0123456789",    2U, ILI9225_CYAN,   ILI9225_BLACK);

    /* scale 1: 6 pixels per character -> whole alphabet on one line. */
    ili9225_draw_text(4U, 150U, "abcdefghijklmnopqrstuvwxyz", 1U,
                      ILI9225_GREEN, ILI9225_BLACK);
    ili9225_draw_text(4U, 165U, "ABCDEFGHIJKLMNOPQRSTUVWXYZ", 1U,
                      ILI9225_GREEN, ILI9225_BLACK);
}

/* ------------------------------------------------------------------ */
/* Application screen ("coal", "temp", time, state)                    */
/* ------------------------------------------------------------------ */

#define TEXT_SCALE        2U
#define CHAR_ADVANCE      (6U * TEXT_SCALE)          /* 5 columns + 1 gap */
#define CHAR_HEIGHT       (7U * TEXT_SCALE)
#define LABEL_X           12U
#define VALUE_X           (LABEL_X + 7U * CHAR_ADVANCE)   /* after "coal : " */

#define TIME_Y            30U
#define COAL_Y            90U
#define TEMP_Y            130U
#define STATE_Y           170U

#define COAL_VALUE_CHARS  3U
#define TEMP_VALUE_CHARS  4U      /* 0..1000 needs four digits */

static void draw_white(uint16_t x, uint16_t y, const char *text)
{
    (void)ili9225_draw_text(x, y, text, TEXT_SCALE, ILI9225_WHITE, ILI9225_BLACK);
}

/* Clear the screen and draw the static label "coal : ". */
void ili9225_show_coal_label(void)
{
    ili9225_clear(ILI9225_BLACK);
    draw_white(LABEL_X, COAL_Y, "coal : ");
}

void ili9225_show_coal_value(uint16_t value)
{
    char text[COAL_VALUE_CHARS + 1U];

    if (value > 999U) {
        value = 999U;
    }

    text[0] = (value >= 100U) ? (char)('0' + (value / 100U)) : ' ';
    text[1] = (value >= 10U)  ? (char)('0' + ((value / 10U) % 10U)) : ' ';
    text[2] = (char)('0' + (value % 10U));
    text[3] = '\0';

    ili9225_fill_rect(VALUE_X, COAL_Y, (uint16_t)(COAL_VALUE_CHARS * CHAR_ADVANCE),
                      CHAR_HEIGHT, ILI9225_BLACK);
    draw_white(VALUE_X, COAL_Y, text);
}

void ili9225_show_temp_label(void)
{
    draw_white(LABEL_X, TEMP_Y, "temp : ");
}

void ili9225_show_temp_value(uint16_t value)
{
    char text[TEMP_VALUE_CHARS + 1U];

    if (value > 1000U) {
        value = 1000U;
    }

    text[0] = (value >= 1000U) ? (char)('0' + (value / 1000U)) : ' ';
    text[1] = (value >= 100U)  ? (char)('0' + ((value / 100U) % 10U)) : ' ';
    text[2] = (value >= 10U)   ? (char)('0' + ((value / 10U) % 10U)) : ' ';
    text[3] = (char)('0' + (value % 10U));
    text[4] = '\0';

    ili9225_fill_rect(VALUE_X, TEMP_Y, (uint16_t)(TEMP_VALUE_CHARS * CHAR_ADVANCE),
                      CHAR_HEIGHT, ILI9225_BLACK);
    draw_white(VALUE_X, TEMP_Y, text);
}

/* Time as HH:MM:SS on the top line. */
void ili9225_show_time(uint8_t hour, uint8_t minute, uint8_t second)
{
    char text[9];

    text[0] = (char)('0' + ((hour / 10U) % 10U));
    text[1] = (char)('0' + (hour % 10U));
    text[2] = ':';
    text[3] = (char)('0' + ((minute / 10U) % 10U));
    text[4] = (char)('0' + (minute % 10U));
    text[5] = ':';
    text[6] = (char)('0' + ((second / 10U) % 10U));
    text[7] = (char)('0' + (second % 10U));
    text[8] = '\0';

    ili9225_fill_rect(LABEL_X, TIME_Y, (uint16_t)(8U * CHAR_ADVANCE),
                      CHAR_HEIGHT, ILI9225_BLACK);
    draw_white(LABEL_X, TIME_Y, text);
}

/* State word ("normal", "warn" or "critical") on the bottom line. */
void ili9225_show_state(const char *text)
{
    ili9225_fill_rect(LABEL_X, STATE_Y, 160U, CHAR_HEIGHT, ILI9225_BLACK);
    draw_white(LABEL_X, STATE_Y, text);
}
