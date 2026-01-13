#include "stm32f4xx_hal.h"
#include "main.h"
#include "LORA_E22.h"
#include "string.h"
#include "stdio.h"
#include <stdarg.h>

//	LORA EBYTE E22 connect to UART8 - 115200bps
//	UART8_TX (PE1) - E22_RX
//	UART8_RX (PE0)- E22_TX
//	PF8 - LORA_AUX
//	PF9 - LORA_M1
//	PF10 - LORA_M0


extern UART_HandleTypeDef huart8;
extern uint8_t gps_uart_receive;

uint8_t 	LORA_RX_buff[LORA_RX_BYTE]={0};
uint8_t 	LORA_Data[LORA_RX_BYTE]={0};
uint16_t 	LORA_RX_index = 0;
uint16_t  LORA_RX_timeout = LORA_TIMEOUT;
uint8_t 	LORA_RX_flag = 0;

////////////////////////////////////////////////////////////////////////////////////////////
void Lora_SendChar (char ch)
{
	uint8_t 	buff=ch;
	while (__HAL_UART_GET_FLAG(&huart8,UART_FLAG_TC)== 0)
	{}
		HAL_UART_Transmit(&huart8,&buff,1,LORA_TIMEOUT);
}

////////////////////////////////////////////////////////////////////////////////////////////
void Lora_SendString(const char* s)
{
	char c;
	while ( ( c = *s++) != '\0' ) {
		Lora_SendChar(c);
	}
	//HAL_Delay(1000);
}

////////////////////////////////////////////////////////////////////////////////////////////
/*Ham mo rong tinh nang gui print */
void LORA_SendExtend(long val, int radix, int len) 
{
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
	Lora_SendChar(s[--i]); while (i);

}

////////////////////////////////////////////////////////////////////////////////////////////
void LORA_SendData(const char* str, ...) 
{
    va_list arp;
    int d, r, w, s, l;
    va_start(arp, str);

    while ((d = *str++) != 0) {
	if (d != '%') {
	    Lora_SendChar(d);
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
	    Lora_SendString(va_arg(arp, char*));
	    continue;
	}
	if (d == 'c') {
	    Lora_SendChar((char) va_arg(arp, int));
	    continue;
	}
	if (d == 'u') r = 10;
	if (d == 'd') r = -10;
	if (d == 'X' || d == 'x') r = 16; // 'x' added by mthomas in increase compatibility
	if (d == 'b') r = 2;
	if (!r) break;
	if (l) {
	    LORA_SendExtend((long) va_arg(arp, long), r, w);
	}
	else {
	    if (r > 0)
		LORA_SendExtend((unsigned long) va_arg(arp, int), r, w);
	    else
		LORA_SendExtend((long) va_arg(arp, int), r, w);
	}
    }
    va_end(arp);
		
}

////////////////////////////////////////////////////////////////////////////////////////////
void Lora_GetChar(char ch)
{
	LORA_RX_timeout = LORA_TIMEOUT;
	LORA_RX_buff[LORA_RX_index] = ch;
	if (LORA_RX_index < LORA_RX_BYTE) LORA_RX_index++;
	LORA_RX_buff[LORA_RX_index] = 0;
}
////////////////////////////////////////////////////////////////////////////////
// Receice Data from UART and save to Receice buffer
//void Lora_ReceiceData(char ch)
//{
//	LORA_RX_buff[LORA_RX_index] = ch;  
//	LORA_RX_index++; 
//	if(LORA_RX_index == LORA_RX_BYTE) 
//	{ 
//		 memcpy(LORA_Data,LORA_RX_buff,11);
//		 LORA_RX_index=0; 
//		 LORA_RX_flag=1;
//	}       
//}

////////////////////////////////////////////////////////////////////////////////////////////
void Lora_SetMode(uint8_t mode) 
{
	
	// data sheet claims module needs some extra time after mode setting (2ms)
	// most of my projects uses 10 ms, but 40ms is safer

	HAL_Delay(PIN_RECOVER);
	
	if (mode == MODE_NORMAL) {
		HAL_GPIO_WritePin(LORA_M0_GPIO_Port, LORA_M0_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(LORA_M1_GPIO_Port, LORA_M1_Pin, GPIO_PIN_RESET);
	}
	else if (mode == MODE_WAKEUP) {
		HAL_GPIO_WritePin(LORA_M0_GPIO_Port, LORA_M0_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(LORA_M1_GPIO_Port, LORA_M1_Pin, GPIO_PIN_RESET);
	}
	else if (mode == MODE_POWERDOWN) {
		HAL_GPIO_WritePin(LORA_M0_GPIO_Port, LORA_M0_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(LORA_M1_GPIO_Port, LORA_M1_Pin, GPIO_PIN_SET);
	}
	else if (mode == MODE_PROGRAM) {
		HAL_GPIO_WritePin(LORA_M0_GPIO_Port, LORA_M0_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(LORA_M1_GPIO_Port, LORA_M1_Pin, GPIO_PIN_SET);
	}

	// data sheet says 2ms later control is returned, let's give just a bit more time
	// these modules can take time to activate pins
	HAL_Delay(PIN_RECOVER);
	
	// wait until aux pin goes back low
	//CompleteTask(4000);
	
}

////////////////////////////////////////////////////////////////////////////////////////////
//void Lora_Reset(void)
//{

//	Lora_Select_Mode(MODE_PROGRAM);

//	HAL_Delay(1000);

////	_s->write(0xC4);
////	_s->write(0xC4);
////	_s->write(0xC4);

////	CompleteTask(4000);

//	Lora_Select_Mode(MODE_NORMAL);

////	ReadParameters();
//		
//}

////////////////////////////////////////////////////////////////////////////////////////////
void Lora_Init(void)
{
	Lora_SetMode(MODE_NORMAL);
	HAL_Delay(10);
}

////////////////////////////////////////////////////////////////////////////////////////////////
//void Lora_Config(char* str)
//{
//	
//}


//////////////////////////////////////////////////////////////////////////////////////////////
//void Lora_SetSpeed(uint8_t val) {
//	_Speed = val;
//}

//////////////////////////////////////////////////////////////////////////////////////////////
//void Lora_SetOptions(uint8_t val) {
//	_Options = val;
//}

//////////////////////////////////////////////////////////////////////////////////////////////
//uint8_t Lora_GetSpeed() {
//	return _Speed ;
//}

//////////////////////////////////////////////////////////////////////////////////////////////
//uint8_t Lora_GetOptions() {
//	return _Options;
//}

//////////////////////////////////////////////////////////////////////////////////////////////
///*
//method to set the high bit of the address
//*/


//void EBYTE::SetAddressH(uint8_t val) {
//	_AddressHigh = val;
//}

//uint8_t EBYTE::GetAddressH() {
//	return _AddressHigh;
//}

///*
//method to set the lo bit of the address
//*/

//void EBYTE::SetAddressL(uint8_t val) {
//	_AddressLow = val;
//}


//uint8_t EBYTE::GetAddressL() {
//	return _AddressLow;
//}


///*
//method to set the channel
//*/

//void EBYTE::SetChannel(uint8_t val) {
//	_Channel = val;
//}
//uint8_t EBYTE::GetChannel() {
//	return _Channel;
//}


///*
//method to set the air data rate
//*/

//void EBYTE::SetAirDataRate(uint8_t val) {

//	_AirDataRate = val;
//	BuildSpeedByte();
//	
//}

//uint8_t EBYTE::GetAirDataRate() {
//	return _AirDataRate;
//}


///*
//method to set the parity bit
//*/


//void EBYTE::SetParityBit(uint8_t val) {
//	_ParityBit = val;
//	BuildSpeedByte();
//}
//uint8_t EBYTE::GetParityBit( ) {
//	return _ParityBit;
//}

///*
//method to set the options bits
//*/

//void EBYTE::SetTransmissionMode(uint8_t val) {
//	_OptionTrans = val;
//	BuildOptionByte();
//}
//uint8_t EBYTE::GetTransmissionMode( ) {
//	return _OptionTrans;
//}

//void EBYTE::SetPullupMode(uint8_t val) {
//	_OptionPullup = val;
//	BuildOptionByte();
//}
//uint8_t EBYTE::GetPullupMode( ) {
//	return _OptionPullup;
//}

//void EBYTE::SetWORTIming(uint8_t val) {
//	_OptionWakeup = val;
//	BuildOptionByte();
//}
//uint8_t EBYTE::GetWORTIming() {
//	return _OptionWakeup;
//}

//void EBYTE::SetFECMode(uint8_t val) {
//	_OptionFEC = val;
//	BuildOptionByte();
//}
//uint8_t EBYTE::GetFECMode( ) {
//	return _OptionFEC;
//}

//void EBYTE::SetTransmitPower(uint8_t val) {

//	_OptionPower = val;
//	BuildOptionByte();

//}

//uint8_t EBYTE::GetTransmitPower() {
//	return _OptionPower;
//}



///*
//method to compute the address based on high and low bits
//*/

//void EBYTE::SetAddress(uint16_t Val) {
//	_AddressHigh = ((Val & 0xFFFF) >> 8);
//	_AddressLow = (Val & 0xFF);
//}


///*
//method to get the address which is a collection of hi and lo bytes
//*/


//uint16_t EBYTE::GetAddress() {
//	return (_AddressHigh << 8) | (_AddressLow );
//}

///*
//set the UART baud rate
//*/

//void EBYTE::SetUARTBaudRate(uint8_t val) {
//	_UARTDataRate = val;
//	BuildSpeedByte();
//}

//uint8_t EBYTE::GetUARTBaudRate() {
//	return _UARTDataRate;
//}

///*
//method to build the byte for programming (notice it's a collection of a few variables)
//*/
//void EBYTE::BuildSpeedByte() {
//	_Speed = 0;
//	_Speed = ((_ParityBit & 0xFF) << 6) | ((_UARTDataRate & 0xFF) << 3) | (_AirDataRate & 0xFF);
//}


///*
//method to build the option byte for programming (notice it's a collection of a few variables)
//*/

//void EBYTE::BuildOptionByte() {
//	_Options = 0;
//	_Options = ((_OptionTrans & 0xFF) << 7) | ((_OptionPullup & 0xFF) << 6) | ((_OptionWakeup & 0xFF) << 3) | ((_OptionFEC & 0xFF) << 2) | (_OptionPower&0b11);
//}


///*
//method to save parameters to the module
//*/

//void EBYTE::SaveParameters(uint8_t val) {
//	
//	SetMode(MODE_PROGRAM);
//	
//	// here you can save permanenly or temp
//	
//	_s->write(val);
//	_s->write(_AddressHigh);
//	_s->write(_AddressLow);
//	_s->write(_Speed);
//	_s->write(_Channel);
//	_s->write(_Options);
//	
//	CompleteTask(4000);
//	
//	SetMode(MODE_NORMAL);

//	
//}

