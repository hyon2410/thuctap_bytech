#include "stm32f4xx_hal.h"
#include "main.h"
#include "TFT_LCD_hal.h"

#include "string.h"
#include "stdio.h"
#include <stdarg.h>

extern UART_HandleTypeDef huart3;

uint8_t 	LCD_RX_buff[LCD_RX_BYTE]={0};
uint16_t 	LCD_RX_index = 0;
uint16_t  LCD_RX_timeout = LCD_TIMEOUT;
uint8_t 	LCD_RX_flag = 0;
extern uint8_t		page;

void LCD_ShowAngle(double angle)
{
	uint32_t hang_chuc, hang_donvi;

	angle = angle * 10;
	hang_chuc = (uint32_t) ((uint32_t) angle / 10);
	hang_donvi = (uint32_t) ((uint32_t) angle % 10);
	LCD_Printf("t0.txt=\"%d.%d\"%c%c%c",hang_chuc,hang_donvi,255,255,255);
}


void LCD_Getc(char ch)
{
	LCD_RX_timeout = LCD_TIMEOUT;
	LCD_RX_buff[LCD_RX_index] = ch;
	if (LCD_RX_index < LCD_RX_BYTE) LCD_RX_index++;
	LCD_RX_buff[LCD_RX_index] = 0;
//			if (LCD_RX_buff[0] == 'P')
//			{
//				if ((LCD_RX_buff[1] == 'A')&&(LCD_RX_buff[2] == 'G')&&(LCD_RX_buff[3] == 'E'))
//				{
//					if(LCD_RX_buff[4] =='0') page = PAGE_0;
//					if(LCD_RX_buff[4] =='1') page = PAGE_1;
//					if(LCD_RX_buff[4] =='2') page = PAGE_2;
//					if(LCD_RX_buff[4] =='3') page = PAGE_3;
//					if(LCD_RX_buff[4] =='4') page = PAGE_4;
//				}
//					
//			}	

}

void LCD_Putc (char ch)
{
	uint8_t 	tx_buff=ch;
	while (__HAL_UART_GET_FLAG(&huart3,UART_FLAG_TC)== 0)
	{}
		HAL_UART_Transmit(&huart3,&tx_buff,1,LCD_TIMEOUT);
}

void LCD_Puts(const char* s)
{
	char c;
	while ( ( c = *s++) != '\0' ) {
		LCD_Putc(c);
	}
}

/*Ham mo rong tinh nang gui print */
void LCD_Itoa(long val, int radix, int len) {
    uint8_t c, r, sgn = 0, pad = ' ';
    uint8_t s[20], i = 0;
    uint32_t v;

    if (radix < 0) {
	radix = -radix;
	if (val < 0) {

	    val = -val;
	    sgn = '-';
	}
    }
    v = val;
    r = radix;
    if (len < 0) {
	len = -len;
	pad = '0';
    }
    if (len > 20) return;
    do {
	c = (uint8_t) (v % r);
	if (c >= 10) c += 7;
	c += '0';
	s[i++] = c;
	v /= r;
    } while (v);
    if (sgn) s[i++] = sgn;
    while (i < len)
	s[i++] = pad;
    do
	LCD_Putc(s[--i]); while (i);

}

void LCD_Printf(const char* str, ...) 
{
    va_list arp;
    int d, r, w, s, l;
    va_start(arp, str);

    while ((d = *str++) != 0) {
	if (d != '%') {
	    LCD_Putc(d);
	    continue;
	}
	d = *str++;
	w = r = s = l = 0;
	if (d == '0') {
	    d = *str++;
	    s = 1;
	}
	while ((d >= '0') && (d <= '9')) {
	    w += w * 10 + (d - '0');
	    d = *str++;
	}
	if (s) w = -w;
	if (d == 'l') {
	    l = 1;
	    d = *str++;
	}
	if (!d) break;
	if (d == 's') {
	    LCD_Puts(va_arg(arp, char*));
	    continue;
	}
	if (d == 'c') {
	    LCD_Putc((char) va_arg(arp, int));
	    continue;
	}
	if (d == 'u') r = 10;
	if (d == 'd') r = -10;
	if (d == 'X' || d == 'x') r = 16; // 'x' added by mthomas in increase compatibility
	if (d == 'b') r = 2;
	if (!r) break;
	if (l) {
	    LCD_Itoa((long) va_arg(arp, long), r, w);
	}
	else {
	    if (r > 0)
		LCD_Itoa((unsigned long) va_arg(arp, int), r, w);
	    else
		LCD_Itoa((long) va_arg(arp, int), r, w);
	}
    }
    va_end(arp);
}





