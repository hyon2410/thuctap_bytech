/* --COPYRIGHT--,BSD
 * Copyright (c) 2016, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 * --/COPYRIGHT--*/
/*
 * ADS124S08.c
 *
 */
#include <stdbool.h>
#include <stdint.h>
#include "inc/hw_ssi.h"
#include "driverlib/ssi.h"
#include "settings.h"
#include "inc/hw_ints.h"
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "driverlib/debug.h"
#include "driverlib/fpu.h"
#include "driverlib/gpio.h"
#include "driverlib/interrupt.h"
#include "driverlib/pin_map.h"
#include "driverlib/sysctl.h"
#include "driverlib/systick.h"
#include "driverlib/timer.h"
/* Also include device specific header */
#include "ADS124S08_TI.h"
/* Global variables */
uint8_t registers[NUM_REGISTERS];
extern void DRDY_int(void);
extern bool fStart;
/*
 * Writes the nCS pin low and waits a while for the Tiva to finish working before
 * handing control back to the caller for a SPI transfer.
 */
void clearChipSelect(void){
	GPIOPinWrite(NCS_PORT, NCS_PIN, 0);
}
/*
 * Pulls the nCS pin high. Performs no waiting.
 */
void setChipSelect(void){
	GPIOPinWrite(NCS_PORT, NCS_PIN, 0xFF);
}
/*
 * Initializes device for use in the ADS124S08 EVM.
 *
 * \return True if device is in correct hardware defaults and is connected
 *
 */
int8_t InitDevice(void)
{
	SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);
	GPIOPinTypeGPIOOutput(START_PORT, START_PIN);
	GPIOPinWrite(START_PORT, START_PIN, 0);
	GPIOPinTypeGPIOOutput(RESET_PORT, RESET_PIN);
	GPIOPinTypeGPIOOutput(CKEN_PORT, CKEN_PIN);
	GPIOPinTypeGPIOOutput(FLASH_PORT, FLASH_PIN);
	GPIOPinWrite(FLASH_PORT, FLASH_PIN, 0);
	GPIOPinTypeGPIOInput(DRDY_PORT, DRDY_PIN);
	GPIOIntTypeSet(DRDY_PORT, DRDY_PIN, GPIO_FALLING_EDGE);
	GPIOPinWrite(RESET_PORT, RESET_PIN, RESET_PIN);
	GPIOPinWrite(CKEN_PORT, CKEN_PIN, 0);
	/* Default register settings */
	registers[ID_ADDR_MASK] 	= 0x08;
	registers[STATUS_ADDR_MASK] = 0x80;
	registers[INPMUX_ADDR_MASK]= 0x01;
	registers[PGA_ADDR_MASK] 	= 0x00;
	registers[DATARATE_ADDR_MASK] 	= 0x14;
	registers[REF_ADDR_MASK] 	= 0x10;
	registers[IDACMAG_ADDR_MASK] 	= 0x00;
	registers[IDACMUX_ADDR_MASK] 	= 0xFF;
	registers[VBIAS_ADDR_MASK] 	= 0x00;
	registers[SYS_ADDR_MASK]= 0x10;
	registers[OFCAL0_ADDR_MASK] 	= 0x00;
	registers[OFCAL1_ADDR_MASK] 	= 0x00;
	registers[OFCAL2_ADDR_MASK] 	= 0x00;
	registers[FSCAL0_ADDR_MASK] 	= 0x00;
	registers[FSCAL1_ADDR_MASK] 	= 0x00;
	registers[FSCAL2_ADDR_MASK] 	= 0x40;
	registers[GPIODAT_ADDR_MASK] 	= 0x00;
	registers[GPIOCON_ADDR_MASK]= 0x00;
	fStart = false;
	setChipSelect();
	deassertStart();
	return 1;
}
/*
 * Reads a single register contents from the specified address
 *
 * \param regnum identifies which address to read
 *
 */
char regRead(unsigned int regnum)
{
	int i;
    uint32_t ulDataTx[3];
    uint32_t ulDataRx[3];
	uint32_t junk;
	ulDataTx[0] = REGRD_OPCODE_MASK + (regnum & 0x1f);
	ulDataTx[1] = 0x00;
	ulDataTx[2] = 0x00;
	clearChipSelect();
	/* MUST MUST MUST purge junk from fifo!!!! */
	while(SSIDataGetNonBlocking(SPI_BASE, &junk));
	for(i = 0; i < 3; i++)
		ulDataRx[i] = xferWord(ulDataTx[i]);
	if(regnum < NUM_REGISTERS)
			registers[regnum] = ulDataRx[2];
	setChipSelect();
	return ulDataRx[2];
}
/*
 * Reads a group of registers starting at the specified address
 *
 * \param regnum is addr_mask 8-bit mask of the register from which we start reading
 * \param count The number of registers we wish to read
 * \param *location pointer to the location in memory to write the data
 *
 */
void readRegs(unsigned int regnum, unsigned int count, uint8_t *data)
{
	int i;
    uint32_t ulDataTx[2];
	uint32_t junk;
	ulDataTx[0] = REGRD_OPCODE_MASK + (regnum & 0x1f);
	ulDataTx[1] = count-1;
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
void regWrite(unsigned int regnum, unsigned char data)
{
	unsigned long ulDataTx[3];
	ulDataTx[0] = REGWR_OPCODE_MASK + (regnum & 0x1f);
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
void  writeRegs(unsigned int regnum, unsigned int howmuch, unsigned char *data)
{
	unsigned int i;
    unsigned long ulDataTx[2];
	ulDataTx[0] = REGWR_OPCODE_MASK + (regnum & 0x1f);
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
void reStart(void)
{
	sendCommand(STOP_OPCODE_MASK);
	sendCommand(START_OPCODE_MASK);
	return;
}
/*
 * Sets the GPIO hardware START pin high (red LED)
 *
 */
void assertStart()
{
	fStart = true;
	GPIOPinWrite(START_PORT, START_PIN, START_PIN);
}
/*
 * Sets the GPIO hardware START pin low
 *
 */
void deassertStart()
{
	fStart = false;
	GPIOPinWrite(START_PORT, START_PIN, 0);
}
/*
 * Sets the GPIO hardware external oscillator enable pin high
 *
 */
void assertClock()
{
	GPIOPinWrite(CKEN_PORT, CKEN_PIN, CKEN_PIN);

}
/*
 * Sets the GPIO hardware external oscillator enable pin low
 *
 */
void deassertClock()
{
	GPIOPinWrite(CKEN_PORT, CKEN_PIN, 0);

}
/*
 *
 * Read the last conversion result
 *
 */
int dataRead(uint32_t *dStatus, uint32_t *dData, uint32_t *dCRC)
{
	uint32_t xcrc;
	uint32_t xstatus;
	int iData;
	clearChipSelect();
	if((registers[SYS_ADDR_MASK] & 0x01) == DATA_MODE_STATUS)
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
	if((registers[SYS_ADDR_MASK] & 0x02) == DATA_MODE_CRC)
	{
		xcrc = xferWord(0x00);
		dCRC[0] = (uint8_t)xcrc;
	}
	setChipSelect();
	return iData ;
}
