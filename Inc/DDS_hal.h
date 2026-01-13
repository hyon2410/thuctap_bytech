#ifndef __DDS_H
#define __DDS_H

#include "stm32f4xx_hal.h"

void dds_int(uint8_t dds);
void send_8bit(uint8_t dds);
void send_word(uint8_t dds,uint32_t word);
void set_freq(uint8_t dds,uint32_t freq);

#endif
