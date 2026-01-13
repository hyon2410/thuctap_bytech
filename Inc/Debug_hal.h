#ifndef __DEBUG_H
#define __DEBUG_H

#include "stm32f4xx_hal.h"

//#define LCD_RX_BYTE	3
//#define LCD_TX_BYTE	100
#define	Debug_TIMEOUT	100

void debug_putc (char ch);
void debug_printf(const char* str, ...);

#endif /*__DEBUG_H*/
