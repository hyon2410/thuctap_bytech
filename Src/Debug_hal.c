#include "stm32f4xx_hal.h"
#include "Debug_hal.h"
#include "string.h"
#include "stdio.h"
#include <stdarg.h>

extern UART_HandleTypeDef huart4;

////////////////////////////////////////////////////////////
void debug_putc (char ch)
{
	uint8_t 	tx_buff=ch;
	while (__HAL_UART_GET_FLAG(&huart4,UART_FLAG_TC)== 0)
	{}
		HAL_UART_Transmit(&huart4,&tx_buff,1,Debug_TIMEOUT);
}

////////////////////////////////////////////////////////////
void debug_puts(const char* s)
{
	char c;
	while ( ( c = *s++) != '\0' ) {
		debug_putc(c);
	}
}

////////////////////////////////////////////////////////////
/*Ham mo rong tinh nang debug print */
void debug_itoa(long val, int radix, int len) {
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
	debug_putc(s[--i]); while (i);

}

////////////////////////////////////////////////////////////
void debug_printf(const char* str, ...) {
    va_list arp;
    int d, r, w, s, l;
    va_start(arp, str);

    while ((d = *str++) != 0) {
	if (d != '%') {
	    debug_putc(d);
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
	    debug_puts(va_arg(arp, char*));
	    continue;
	}
	if (d == 'c') {
	    debug_putc((char) va_arg(arp, int));
	    continue;
	}
	if (d == 'u') r = 10;
	if (d == 'd') r = -10;
	if (d == 'X' || d == 'x') r = 16; // 'x' added by mthomas in increase compatibility
	if (d == 'b') r = 2;
	if (!r) break;
	if (l) {
	    debug_itoa((long) va_arg(arp, long), r, w);
	}
	else {
	    if (r > 0)
		debug_itoa((unsigned long) va_arg(arp, int), r, w);
	    else
		debug_itoa((long) va_arg(arp, int), r, w);
	}
    }
    va_end(arp);
}

////////////////////////////////////////////////////////////
//void debug(void)
//{
//	
//}


