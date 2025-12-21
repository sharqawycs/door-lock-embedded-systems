/*****************************************************************************
 * File: i2c_lcd.c
 * Description: Wrapper for 4-bit LCD Driver - Maintains I2C LCD API compatibility
 * This file wraps the 4-bit LCD driver to maintain compatibility with existing code
 * that was written for I2C LCD.
 *****************************************************************************/

#include "../HAL/i2c_lcd.h"
#include "../HAL/lcd_4bit.h"
#include "../MCAL/systick.h"
#include <stdint.h>

// Dummy I2C address for compatibility
#define LCD_ADDR        0x27

// Dummy address variable for compatibility
static uint8_t lcd_i2c_addr = LCD_ADDR;

/******************************************************************************
 *                          Wrapper Functions                                  *
 ******************************************************************************/

void I2C0_Init(void)
{
    // No I2C initialization needed for 4-bit LCD
    // This function is kept for compatibility
}

void lcd_init(uint8_t addr)
{
    // Initialize 4-bit LCD (ignore I2C address parameter)
    LCD_Init();
}

void lcd_send_cmd(uint8_t cmd)
{
    LCD_SendCommand(cmd);
}

void lcd_send_data(uint8_t data)
{
    LCD_SendData(data);
}

void lcd_print_char(char c)
{
    LCD_SendData((uint8_t)c);
}

void lcd_print_str(const char *s)
{
    LCD_WriteString(s);
}

void lcd_clear(void)
{
    LCD_Clear();
}

void lcd_set_cursor(uint8_t row, uint8_t col)
{
    LCD_SetCursor(row, col);
}

void lcd_set_backlight(uint8_t on)
{
    // No backlight control for 4-bit LCD
    // This function is kept for compatibility
}

uint8_t i2c_scan_first(void)
{
    return LCD_ADDR;
}

uint8_t i2c_find_device(void)
{
    return LCD_ADDR;
}

int i2c_probe_addr(uint8_t addr)
{
    // Always return success for compatibility
    return 1;
}

void lcd_set_addr(uint8_t addr)
{
    lcd_i2c_addr = addr;
}

uint8_t lcd_get_addr(void)
{
    return lcd_i2c_addr;
}

/******************************************************************************
 *                          Utility Functions                                  *
 ******************************************************************************/

void display_message(const char *msg, uint8_t row, uint8_t col)
{
    LCD_SetCursor(row, col);
    LCD_WriteString(msg);
}

void clear_line(uint8_t row)
{
    LCD_SetCursor(row, 0);
    LCD_WriteString("                ");
    LCD_SetCursor(row, 0);
}
