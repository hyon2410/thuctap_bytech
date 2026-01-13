#ifndef __LCD_GUI_H
#define __LCD_GUI_H

#include "stm32f4xx_hal.h"

#define LCD_RX_BYTE	1000
#define LCD_TX_BYTE	1000
#define	LCD_TIMEOUT	50

void LCD_Getc (char ch);
void LCD_Putc (char ch);
void LCD_Printf(const char* str, ...);

void LCD_ShowCompass(double value);
void LCD_ShowAngle(double angle);




#endif


