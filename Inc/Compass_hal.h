#ifndef __COMPASS_H
#define __COMPASS_H
#include "stm32f4xx_hal.h"

//#define	PHASE_X HAL_GPIO_ReadPin(PHASE_X_GPIO_Port, PHASE_X_Pin)
//#define	PHASE_Y HAL_GPIO_ReadPin(PHASE_X_GPIO_Port, PHASE_Y_Pin)
//#define	PHASE_Z HAL_GPIO_ReadPin(PHASE_X_GPIO_Port, PHASE_Z_Pin)
#define PI 3.14159265

void set_default_calibration(void);
//void calib(void);
//double direction_cal(int32_t x_axis, int32_t y_axis);

void save_freq_ss1 (uint32_t freq);
void save_freq_ss2 (uint32_t freq);
void save_freq_ss3 (uint32_t freq);

void save_max_ph0_ss1 (uint16_t value);
void save_max_ph1_ss1 (uint16_t value);
void save_max_ph0_ss2 (uint16_t value);
void save_max_ph1_ss2 (uint16_t value);
void save_max_ph0_ss3 (uint16_t value);
void save_max_ph1_ss3 (uint16_t value);

void save_kx_calib(float value);
void save_ky_calib(float value);
void save_kz_calib(float value);

uint32_t load_freq_ss1(void);
uint32_t load_freq_ss2(void);
uint32_t load_freq_ss3(void);

uint16_t load_max_ph0_ss1(void);
uint16_t load_max_ph1_ss1(void);
uint16_t load_max_ph0_ss2(void);
uint16_t load_max_ph1_ss2(void);
uint16_t load_max_ph0_ss3(void);
uint16_t load_max_ph1_ss3(void);
		
float load_kx_calib(void);
float load_ky_calib(void);
float load_kz_calib(void);

#endif

