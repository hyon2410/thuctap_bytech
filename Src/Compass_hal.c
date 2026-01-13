#include "stm32f4xx_hal.h"
#include "main.h"
#include "Compass_hal.h"
#include "math.h"
//#include "debug.h"
#include "Eeprom_hal.h"
#include "DDS_hal.h"

int32_t	max_ph0_ox, max_ph1_ox, max_ph0_oy, max_ph1_oy, max_ph0_oz, max_ph1_oz;
int32_t	max_ox, max_oy, max_oz;
int32_t	adc_ox, adc_oy, adc_oz;
int32_t	offset_ox, offset_oy, offset_oz;
uint8_t	offset_mode = 0;
int32_t ox_current = 0, oy_current = 0, oz_current = 0;
extern uint8_t calib_state;
extern uint32_t 	default_freq_ss1;
extern uint32_t 	default_freq_ss2;
extern uint32_t 	default_freq_ss3;

#define	add_f1_low 	0
#define	add_f1_high 1
#define	add_f2_low 	2
#define	add_f2_high	3
#define	add_f3_low 	4
#define	add_f3_high	5

#define	add_max_ph0_ss1		6
#define	add_max_ph1_ss1		7
#define	add_max_ph0_ss2		8
#define	add_max_ph1_ss2		9
#define	add_max_ph0_ss3		10
#define	add_max_ph1_ss3		11

#define	add_kx_calib_int	12
#define	add_kx_calib_odd	13
#define	add_ky_calib_int	14
#define	add_ky_calib_odd	15
#define	add_kz_calib_int	16
#define	add_kz_calib_odd	17

uint16_t	stored_freq_ss1_low;
uint16_t	stored_freq_ss1_high;
uint16_t	stored_freq_ss2_low;
uint16_t	stored_freq_ss2_high;
uint16_t	stored_freq_ss3_low;
uint16_t	stored_freq_ss3_high;

uint16_t	stored_max_ph0_ss1;
uint16_t	stored_max_ph1_ss1;
uint16_t	stored_max_ph0_ss2;
uint16_t	stored_max_ph1_ss2;
uint16_t	stored_max_ph0_ss3;
uint16_t	stored_max_ph1_ss3;

uint16_t	stored_kx_calib_int;
uint16_t	stored_kx_calib_odd;
uint16_t	stored_ky_calib_int;
uint16_t	stored_ky_calib_odd;
uint16_t	stored_kz_calib_int;
uint16_t	stored_kz_calib_odd;

uint16_t VirtAddVarTab[NB_OF_VAR] = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17};

void set_default_calibration(void)
{
	//load default frequencies from eeprom
	set_freq(1,load_freq_ss1());
	set_freq(2,load_freq_ss2());	
	set_freq(3,load_freq_ss3());	
	//load
	max_ph0_ox = load_max_ph0_ss1();
	max_ph1_ox = load_max_ph1_ss1();
	max_ph0_oy = load_max_ph0_ss2();
	max_ph1_oy = load_max_ph1_ss2();
	max_ph0_oz = load_max_ph0_ss3();
	max_ph1_oz = load_max_ph1_ss3();
//  
	max_ph0_ox = 2229;
	max_ph1_ox = 2340;
	max_ph0_oy = 2211;
	max_ph1_oy = 2293;
	
	offset_ox = (int32_t) (max_ph1_ox - max_ph0_ox) / 2;
	offset_oy = (int32_t) (max_ph1_oy - max_ph0_oy) / 2;
	max_ox = (max_ph0_ox + max_ph1_ox) / 2;
	max_oy = (max_ph0_oy + max_ph1_oy) / 2;

}

///////////////////////////////////////////////////
uint32_t load_freq_ss1(void)
{
	EE_ReadVariable(VirtAddVarTab[add_f1_low], &stored_freq_ss1_low);
	EE_ReadVariable(VirtAddVarTab[add_f1_high], &stored_freq_ss1_high);
	return ( stored_freq_ss1_high * 0xFFFF + stored_freq_ss1_low);
}

///////////////////////////////////////////////////
uint32_t load_freq_ss2(void)
{
	EE_ReadVariable(VirtAddVarTab[add_f2_low], &stored_freq_ss2_low);
	EE_ReadVariable(VirtAddVarTab[add_f2_high], &stored_freq_ss2_high);
	return (uint32_t) (stored_freq_ss2_high * 0xFFFF + stored_freq_ss2_low);
}

///////////////////////////////////////////////////
uint32_t load_freq_ss3(void)
{
	EE_ReadVariable(VirtAddVarTab[add_f3_low], &stored_freq_ss3_low);
	EE_ReadVariable(VirtAddVarTab[add_f3_high], &stored_freq_ss3_high);
	return (uint32_t) (stored_freq_ss3_high * 0xFFFF + stored_freq_ss3_low);
}

///////////////////////////////////////////////////
uint16_t	load_max_ph0_ss1(void)
{
	EE_ReadVariable(VirtAddVarTab[add_max_ph0_ss1],&stored_max_ph0_ss1);
	return stored_max_ph0_ss1;
}

///////////////////////////////////////////////////
uint16_t	load_max_ph1_ss1(void)
{
	EE_ReadVariable(VirtAddVarTab[add_max_ph1_ss1],&stored_max_ph1_ss1);
	return stored_max_ph1_ss1;
}

///////////////////////////////////////////////////
uint16_t	load_max_ph0_ss2(void)
{
	EE_ReadVariable(VirtAddVarTab[add_max_ph0_ss2],&stored_max_ph0_ss2);
	return stored_max_ph0_ss2;
}

///////////////////////////////////////////////////
uint16_t	load_max_ph1_ss2(void)
{
	EE_ReadVariable(VirtAddVarTab[add_max_ph1_ss2],&stored_max_ph1_ss2);
	return stored_max_ph1_ss2;
}

///////////////////////////////////////////////////
uint16_t	load_max_ph0_ss3(void)
{
	EE_ReadVariable(VirtAddVarTab[add_max_ph0_ss3],&stored_max_ph0_ss3);
	return stored_max_ph0_ss3;
}

///////////////////////////////////////////////////
uint16_t	load_max_ph1_ss3(void)
{
	EE_ReadVariable(VirtAddVarTab[add_max_ph1_ss3],&stored_max_ph1_ss3);
	return stored_max_ph1_ss3;
}

///////////////////////////////////////////////////
float load_kx_calib(void)
{
	EE_ReadVariable(VirtAddVarTab[add_kx_calib_int], &stored_kx_calib_int);
	EE_ReadVariable(VirtAddVarTab[add_kx_calib_odd], &stored_kx_calib_odd);
	return (float) (stored_kx_calib_int) + (float)(stored_kx_calib_odd)/(10^sizeof(stored_kx_calib_int));
}

///////////////////////////////////////////////////
float load_ky_calib(void)
{
	EE_ReadVariable(VirtAddVarTab[add_ky_calib_int], &stored_ky_calib_int);
	EE_ReadVariable(VirtAddVarTab[add_ky_calib_odd], &stored_ky_calib_odd);
	return (float) (stored_ky_calib_int) + (float)(stored_ky_calib_odd)/(10^sizeof(stored_ky_calib_int));
}

///////////////////////////////////////////////////
float load_kz_calib(void)
{
	EE_ReadVariable(VirtAddVarTab[add_kz_calib_int], &stored_kz_calib_int);
	EE_ReadVariable(VirtAddVarTab[add_kz_calib_odd], &stored_kz_calib_odd);
	return (float) (stored_kz_calib_int) + (float)(stored_kz_calib_odd)/(10^sizeof(stored_kz_calib_int));
}



///////////////////////////////////////////////////
void save_freq_ss1 (uint32_t freq)
{
	uint16_t freq_ss1_low, freq_ss1_high;
	freq_ss1_high = freq / 0xFFFF;
	freq_ss1_low = freq % 0xFFFF;
	EE_WriteVariable(VirtAddVarTab[add_f1_low],freq_ss1_low);
	EE_WriteVariable(VirtAddVarTab[add_f1_high],freq_ss1_high);
}

///////////////////////////////////////////////////
void save_freq_ss2 (uint32_t freq)
{
	uint16_t freq_ss2_low, freq_ss2_high;
	freq_ss2_high = freq / 0xFFFF;
	freq_ss2_low = freq % 0xFFFF;
	EE_WriteVariable(VirtAddVarTab[add_f2_low],freq_ss2_low);
	EE_WriteVariable(VirtAddVarTab[add_f2_high],freq_ss2_high);
}

///////////////////////////////////////////////////
void save_freq_ss3 (uint32_t freq)
{
	uint16_t freq_ss3_low, freq_ss3_high;
	freq_ss3_high = freq / 0xFFFF;
	freq_ss3_low = freq % 0xFFFF;
	EE_WriteVariable(VirtAddVarTab[add_f3_low],freq_ss3_low);
	EE_WriteVariable(VirtAddVarTab[add_f3_high],freq_ss3_high);
}

///////////////////////////////////////////////////
void save_max_ph0_ss1 (uint16_t value)
{
	EE_WriteVariable(VirtAddVarTab[add_max_ph0_ss1],value);
}

///////////////////////////////////////////////////
void save_max_ph1_ss1 (uint16_t value)
{
	EE_WriteVariable(VirtAddVarTab[add_max_ph1_ss1],value);
}

///////////////////////////////////////////////////
void save_max_ph0_ss2 (uint16_t value)
{
	EE_WriteVariable(VirtAddVarTab[add_max_ph0_ss2],value);
}

///////////////////////////////////////////////////
void save_max_ph1_ss2 (uint16_t value)
{
	EE_WriteVariable(VirtAddVarTab[add_max_ph1_ss2],value);
}

///////////////////////////////////////////////////
void save_max_ph0_ss3 (uint16_t value)
{
	EE_WriteVariable(VirtAddVarTab[add_max_ph0_ss3],value);
}

///////////////////////////////////////////////////
void save_max_ph1_ss3 (uint16_t value)
{
	EE_WriteVariable(VirtAddVarTab[add_max_ph1_ss3],value);
}

///////////////////////////////////////////////////
void save_kx_calib(float value)
{
	uint16_t value_odd, value_int;
	value_int = (uint16_t)value;
	value_odd = (uint16_t)(value*100) - value_int*100;
	EE_WriteVariable(VirtAddVarTab[add_kx_calib_int],value_int);
	EE_WriteVariable(VirtAddVarTab[add_kx_calib_odd],value_odd);
}

///////////////////////////////////////////////////
void save_ky_calib(float value)
{
	uint16_t value_odd, value_int;
	value_int = (uint16_t)value;
	value_odd = (uint16_t)(value*100) - value_int*100;
	EE_WriteVariable(VirtAddVarTab[add_ky_calib_int],value_int);
	EE_WriteVariable(VirtAddVarTab[add_ky_calib_odd],value_odd);
}

///////////////////////////////////////////////////
void save_kz_calib(float value)
{
	uint16_t value_odd, value_int;
	value_int = (uint16_t)value;
	value_odd = (uint16_t)(value*100) - value_int*100;
	EE_WriteVariable(VirtAddVarTab[add_kz_calib_int],value_int);
	EE_WriteVariable(VirtAddVarTab[add_kz_calib_odd],value_odd);
}

