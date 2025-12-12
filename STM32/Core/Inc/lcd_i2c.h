/*
 * lcd_i2c.h
 *
 *  Created on: 9 Dec 2025
 *      Author: dell pro
 */

#ifndef INC_LCD_I2C_H_
#define INC_LCD_I2C_H_


#include "main.h"

#include "stm32f1xx_hal.h"
#include "global.h"

extern I2C_HandleTypeDef hi2c1;

#define SLAVE_ADDRESS_LCD (0x21 << 1)

void lcd_init (void);
void lcd_send_cmd (char cmd);
void lcd_send_data (char data);
void lcd_send_string (char *str);
void lcd_clear_display (void);
void lcd_goto_XY (int row, int col);
void lcd_send_number(uint8_t num);

void updateLCDBuffer_Auto();
void updateLCDBuffer_Manual();
void updateLCDBuffer_Tunning();
void updateLCDBuffer();
#endif /* INC_LCD_I2C_H_ */
