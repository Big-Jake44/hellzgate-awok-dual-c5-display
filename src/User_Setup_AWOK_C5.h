// TFT_eSPI setup for the AWOK Dual C5 Touch WHITE-port screen chip (ESP32-C5-WROOM-1U):
// 2.8" 240x320 ILI9341, XPT2046 resistive touch on the SAME SPI bus, SD card on the same bus (CS 10).
// Pins from dagnazty/awokxdag board_pins.h, Baph0Mau5/rune boards.conf, bmorcelli/Launcher marauder-v8,
// SquachWatch-CYD include/marauder_v8_user_setup.h. TOUCH_CS: 3 or 9, passed as -DHZ_AWOK_TOUCH_CS=.
// Use with  -DHZ_BOARD_AWOK_C5=1 -DUSER_SETUP_LOADED=1 -include <this file>
#ifndef USER_SETUP_LOADED
#define USER_SETUP_LOADED 1
#endif
#define USER_SETUP_ID 3500
#define ILI9341_DRIVER
#define TFT_WIDTH  240
#define TFT_HEIGHT 320
#define TFT_RGB_ORDER TFT_BGR
#define TFT_INVERSION_OFF
#define TFT_MISO  2
#define TFT_MOSI  7
#define TFT_SCLK  6
#define TFT_CS   23
#define TFT_DC   24
#define TFT_RST  -1
#define TFT_BL    8
#define TFT_BACKLIGHT_ON HIGH
#ifndef HZ_AWOK_TOUCH_CS
#define HZ_AWOK_TOUCH_CS 3
#endif
#define TOUCH_CS HZ_AWOK_TOUCH_CS
#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_GFXFF
#define SMOOTH_FONT
#define SPI_FREQUENCY       20000000
#define SPI_READ_FREQUENCY  20000000
#define SPI_TOUCH_FREQUENCY  2500000
