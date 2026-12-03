/*
 * lcd_3.h
 *
 *  Created on: Jun 14, 2026
 *      Author: Adarsh Maurya
 */

#ifndef INC_LCD_3_H_
#define INC_LCD_3_H_

#include "main.h"

// LCD pin mapping
#define LCD_RS_GPIO_Port GPIOB
#define LCD_RS_Pin       GPIO_PIN_14

#define LCD_EN_GPIO_Port GPIOB
#define LCD_EN_Pin       GPIO_PIN_10

#define LCD_D4_GPIO_Port GPIOB
#define LCD_D4_Pin       GPIO_PIN_11

#define LCD_D5_GPIO_Port GPIOB
#define LCD_D5_Pin       GPIO_PIN_13

#define LCD_D6_GPIO_Port GPIOB
#define LCD_D6_Pin       GPIO_PIN_0

#define LCD_D7_GPIO_Port GPIOB
#define LCD_D7_Pin       GPIO_PIN_1

#define LCD_BL_GPIO_Port GPIOB
#define LCD_BL_Pin       GPIO_PIN_12

// Functions
void LCD_Init(void);
void LCD_Clear(void);
void LCD_SendString(char *str);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_SendChar(char c);

#endif /* INC_LCD_3_H_ */
