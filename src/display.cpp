#include <Wire.h>
#include <Arduino.h>
#include <Adafruit_I2CDevice.h>
#include <Adafruit_Sensor.h>
#include <U8g2lib.h>

// Setup OLED Display
U8G2_SSD1306_128X32_UNIVISION_F_HW_I2C oled(U8G2_R0, /* SCL*/ SCL, /* SDA*/ SDA, /* RST*/ U8X8_PIN_NONE);
// U8G2_SH1106_128X64_NONAME_F_HW_I2C oled(U8G2_R0, SCL, SDA, U8X8_PIN_NONE);  // average display
void initDisplay()
{
    oled.begin();
    oled.clearBuffer();
    oled.sendBuffer();
}

void drawLockScreen(const char *message)
{
    // Clear display buffer
    oled.clearBuffer();

    // Draw the outer border
    oled.drawFrame(0, 0, 128, 32);

    // Draw the text in the center of the screen
    oled.setFont(u8g2_font_helvB08_tr); // Choose a readable font
    int16_t textWidth = oled.getStrWidth(message);
    int16_t textX = (128 - textWidth) / 2; // Center the text horizontally
    int16_t textY = (32 / 2) + 4;          // Center the text vertically (adjusted for baseline)

    oled.drawStr(textX, textY, message);

    // Send the buffer to the display
    oled.sendBuffer();
}

void drawDefaultScreen()
{
    // Clear display buffer
    oled.clearBuffer();

    // Draw the outer border
    oled.drawFrame(0, 0, 128, 32);

    // Draw the text in the center of the screen
    const char *message = "Scan Card...";

    oled.setFont(u8g2_font_helvB10_tr); // Choose a readable font
    int16_t textWidth = oled.getStrWidth(message);
    int16_t textX = (128 - textWidth) / 2; // Center the text horizontally
    int16_t textY = (32 / 2) + 4;          // Center the text vertically (adjusted for baseline)

    oled.drawStr(textX, textY, message);

    // Send the buffer to the display
    oled.sendBuffer();
}

void blankDisplay()
{
    oled.clearBuffer();
    oled.sendBuffer();
}