#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);

#define SENSOR_ADDR 0x28

void setup()
{
  Serial.begin(9600);
  Wire.begin();

  oled.begin();
}

void loop()
{
  Wire.requestFrom(SENSOR_ADDR, 4);

  if (Wire.available() == 4)
  {
    uint8_t byte1 = Wire.read();
    uint8_t byte2 = Wire.read();
    Wire.read();
    Wire.read();

    int rawPressure = ((byte1 & 0x3F) << 8) | byte2;

    float pressure = ((rawPressure - 1638.0) * 150.0) / (14745.0 - 1638.0);

    Serial.print("Pressure: ");
    Serial.print(pressure);
    Serial.println(" PSI");

    oled.clearBuffer();

    oled.setFont(u8g2_font_ncenB10_tr);
    oled.drawStr(0,18,"Pressure");

    char buf[20];
    sprintf(buf,"%.2f PSI",pressure);

    oled.setFont(u8g2_font_ncenB14_tr);
    oled.drawStr(0,50,buf);

    oled.sendBuffer();
  }

  delay(500);
}