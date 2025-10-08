/*
 * OLED_SSD1306.h
 *
 *  Created on: Jul 13, 2025
 *      Author: Admin
 */

#ifndef INC_OLED_SSD1306_H_
#define INC_OLED_SSD1306_H_

#include <stdint.h>
#include "stm32h7xx_hal.h"
#include <string.h>

#define OLED_ADDR               0x78 // Or 0x3C << 1
#define WIDTH                   128
#define HEIGHT                  32
#define PAGES                   (HEIGHT / 8)
#define BUFSIZE                 (WIDTH * PAGES)

#define SSD1306_COMMAND         0x00
#define SSD1306_DATA            0x40

void oled_command(I2C_HandleTypeDef *hi2c1, uint8_t cmd);
void oled_writedata(I2C_HandleTypeDef *hi2c1, uint8_t* data, int size);
void oled_init(I2C_HandleTypeDef *hi2c1);
void oled_clear();
void oled_draw_pixel(int x, int y);
void oled_draw_char(int x, int y, char c);
void oled_draw_string(int x, int y, const char* str);
void oled_display(I2C_HandleTypeDef *hi2c1);
void Init_OLED(I2C_HandleTypeDef *hi2c1);
#endif /* INC_OLED_SSD1306_H_ */
