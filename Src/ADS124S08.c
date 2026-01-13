#include "stm32f4xx_hal.h"
#include "main.h"
#include "ADS124S08.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "math.h"

/* Global variables */
uint8_t registers[NUM_REGISTERS];
uint8_t 	ADC_RX_buff[ADC_RX_Byte]={0};
uint8_t 	ADC_TX_buff[ADC_RX_Byte]={0};
uint16_t 	ADC_RX_index = 0;
uint16_t  ADC_RX_timeout = ADC_Timeout;
uint8_t 	ADC_RX_flag = 0;
uint8_t 	adc_converting_flag=0, adc_start_flag=0,adc_stop_flag=0;
uint8_t 	adc_buffer=0;

extern SPI_HandleTypeDef hspi1;

extern void DRDY_int(void);

/*
 * Writes the nCS pin low and waits a while for the device to finish working before
 * handing control back to the caller for a SPI transfer.
 */
void Connect_ADC(void){
	HAL_GPIO_WritePin(ADC_CS_GPIO_Port,ADC_CS_Pin,GPIO_PIN_RESET);
}
/*
 * Pulls the nCS pin high. Performs no waiting.
 */
void Disconnect_ADC(void){
	HAL_GPIO_WritePin(ADC_CS_GPIO_Port,ADC_CS_Pin,GPIO_PIN_SET);
}
/*
 * Sets the GPIO hardware START pin high (red LED)
 *
 */
void Start_convert_ADC()
{
	adc_start_flag = 1;
	HAL_GPIO_WritePin(ADC_START_GPIO_Port, ADC_START_Pin, GPIO_PIN_SET);
}
/*
 * Sets the GPIO hardware START pin low
 *
 */
void Stop_convert_ADC()
{
	adc_start_flag = 0;
	HAL_GPIO_WritePin(ADC_START_GPIO_Port, ADC_START_Pin, GPIO_PIN_RESET);
}
/*
 * Sets the GPIO hardware external oscillator enable pin high
 *
 */
void Enable_Clock_ADC()
{
	HAL_GPIO_WritePin(ADC_SCK_SPI1_GPIO_Port, ADC_SCK_SPI1_Pin,1);
	
}
/*
 * Sets the GPIO hardware external oscillator enable pin low
 *
 */
void Disable_Clock_ADC()
{
	HAL_GPIO_WritePin(ADC_SCK_SPI1_GPIO_Port, ADC_SCK_SPI1_Pin,0);

}
/*
 * Initializes device for use in the ADS124S08 EVM.
 *
 * \return True if device is in correct hardware defaults and is connected
 *
 */
int8_t ADC_Init(void)
{

	HAL_GPIO_WritePin(ADC_START_GPIO_Port,ADC_START_Pin,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(ADC_RESET_GPIO_Port,ADC_RESET_Pin,GPIO_PIN_SET);
	HAL_GPIO_WritePin(ADC_SCK_SPI1_GPIO_Port,ADC_SCK_SPI1_Pin,GPIO_PIN_RESET);
	/* Default register settings */
	registers[ID_ADDR] 	= 0x08;
	registers[STATUS_ADDR] = 0x80;
	registers[INPMUX_ADDR]= 0x01;
	registers[PGA_ADDR] 	= 0x00;
	registers[DATARATE_ADDR] 	= 0x14;
	registers[REF_ADDR] 	= 0x10;
	registers[IDACMAG_ADDR] 	= 0x00;
	registers[IDACMUX_ADDR] 	= 0xFF;
	registers[VBIAS_ADDR] 	= 0x00;
	registers[SYS_ADDR]= 0x10;
	registers[OFCAL0_ADDR] 	= 0x00;
	registers[OFCAL1_ADDR] 	= 0x00;
	registers[OFCAL2_ADDR] 	= 0x00;
	registers[FSCAL0_ADDR] 	= 0x00;
	registers[FSCAL1_ADDR] 	= 0x00;
	registers[FSCAL2_ADDR] 	= 0x40;
	registers[GPIODAT_ADDR] 	= 0x00;
	registers[GPIOCON_ADDR]= 0x00;
	adc_start_flag = 0;
	Connect_ADC();
	Stop_convert_ADC();
	return 1;
}
/*
 * Reads a single register contents from the specified address
 *
 * \param regnum identifies which address to read
 *
 */
char ADC_Read_Single_Register(unsigned int regnum)
{
	int i;
    uint32_t DataTx[3];
    uint32_t DataRx[3];
	uint32_t junk;
	DataTx[0] = REGRD_OPCODE + (regnum & 0x1f);
	DataTx[1] = 0x00;
	DataTx[2] = 0x00;
	ADC_enable();
	/* MUST MUST MUST purge junk from fifo!!!! */
	while(SSIDataGetNonBlocking(SPI_BASE, &junk));
	for(i = 0; i < 3; i++)
	{
		HAL_SPI_Transmit_IT
		HAL_SPI_Receive_DMA(&hspi1,&adc_buffer,1);
		DataRx[i] = adc_buffer;
	}
	if(regnum < NUM_REGISTERS)
			registers[regnum] = DataRx[2];
	setChipSelect();
	return DataRx[2];
}
/*
 * Reads a group of registers starting at the specified address
 *
 * \param regnum is addr_mask 8-bit mask of the register from which we start reading
 * \param count The number of registers we wish to read
 * \param *location pointer to the location in memory to write the data
 *
 */
void ADC_Read_Group_Registers(unsigned int regnum, unsigned int count, uint8_t *Data)
{
	int i;
    uint32_t DataTx[2];
	uint32_t junk;
	DataTx[0] = REGRD_OPCODE + (regnum & 0x1f);
	DataTx[1] = count-1;
	clearChipSelect();
	/* MUST MUST MUST purge junk from fifo!!!! */
	while(SSIDataGetNonBlocking(SPI_BASE, &junk));
	xferWord(ulDataTx[0]);
	xferWord(ulDataTx[1]);
	for(i = 0; i < count; i++)
	{
		data[i] = xferWord(0);
		if(regnum+i < NUM_REGISTERS)
			registers[regnum+i] = data[i];
	}
	setChipSelect();
}
/*
 * Writes a single of register with the specified data
 *
 * \param regnum addr_mask 8-bit mask of the register to which we start writing
 * \param data to be written
 *
 */
void ADC_Write_Single_Register(unsigned int regnum, unsigned char data)
{
	unsigned long ulDataTx[3];
	ulDataTx[0] = REGWR_OPCODE + (regnum & 0x1f);
	ulDataTx[1] = 0x00;
	ulDataTx[2] = data;
	clearChipSelect();
	xferWord(ulDataTx[0]);
	xferWord(ulDataTx[1]);
	xferWord(ulDataTx[2]);
	setChipSelect();
	return;
}
/*
 * Writes a group of registers starting at the specified address
 *
 * \param regnum is addr_mask 8-bit mask of the register from which we start writing
 * \param count The number of registers we wish to write
 * \param *location pointer to the location in memory to read the data
 *
 */
void  ADC_Write_Group_Register(unsigned int regnum, unsigned int howmuch, unsigned char *data)
{
	unsigned int i;
    unsigned long ulDataTx[2];
	ulDataTx[0] = REGWR_OPCODE + (regnum & 0x1f);
	ulDataTx[1] = howmuch-1;
	clearChipSelect();
	xferWord(ulDataTx[0]);
	xferWord(ulDataTx[1]);
	for(i=0; i < howmuch; i++)
	{
		xferWord((unsigned long)data[i]);
		if(regnum+i < NUM_REGISTERS)
			registers[regnum+i] = data[i];
	}
	setChipSelect();
	return;
}
/*
 * Sends a command to the ADS124S08
 *
 * \param op_code is the command being issued
 *
 */
void sendCommand(uint8_t op_code)
{
	clearChipSelect();
	xferWord(op_code);
	setChipSelect();
	return;
}
/*
 * Sends a STOP/START command sequence to the ADS124S08 to restart conversions (SYNC)
 *
 */
void ADC_Restart(void)
{
	sendCommand(STOP_OPCODE);
	sendCommand(START_OPCODE);
	return;
}
/*
 *
 * Read the last conversion result
 *
 */
int ADC_Read_Data(uint32_t *dStatus, uint32_t *dData, uint32_t *dCRC)
{
	uint32_t xcrc;
	uint32_t xstatus;
	int iData;
	clearChipSelect();
	if((registers[SYS_ADDR] & 0x01) == DATA_MODE_STATUS)
	{
		xstatus = xferWord(0x00);
		dStatus[0] = (uint8_t)xstatus;
	}

	// get the conversion data
	iData = xferWord(0x00);
	iData = (iData<<8) + xferWord(0x00);
#ifdef ADS124S08
	iData = (iData<<8) + xferWord(0x00);
#endif
	if((registers[SYS_ADDR] & 0x02) == DATA_MODE_CRC)
	{
		xcrc = xferWord(0x00);
		dCRC[0] = (uint8_t)xcrc;
	}
	setChipSelect();
	return iData ;
}
