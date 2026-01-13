#include "stm32f4xx_hal.h"
#include "main.h"
#include "GPS_L70_hal.h"
#include "Debug_hal.h"

#include "string.h"
#include "stdio.h"
#include "stdlib.h"
#include <stdarg.h>

//GPS L70 connect to UART7 - 115200bps
//GPS_RX - UART7_TX (PE8)
//GPS_TX - UART7_RX (PE7)
//GPS_RESET - PG0
//GPS_PWR- PG1

extern UART_HandleTypeDef huart7;

extern uint8_t gps_uart_receive;
uint8_t gps_buff[GPS_BUFFER_SIZE]={0}; 
uint8_t gps_data_buff[GPS_BUFFER_SIZE]={0}; 
uint8_t gps_data[GPRMC_BUFFER_SIZE]={0}; 
int16_t gps_index=0;
//uint8_t gps_flag = 0;
char		Data_Buffer[12];
uint8_t	part_number=0;
unsigned char hour=0, minute=0, second=0;
uint8_t state=0;
unsigned char date=0,month=0,year=0;
uint32_t	time = 0, day = 0;
uint32_t latitude=0, longitude=0;
uint32_t lat_degree=0, lat_minute=0, lat_second=0;
uint32_t lon_degree=0, lon_minute=0, lon_second=0;
unsigned char	lat_area=0,lon_area=0;

union  GPSDataStruct			/*!< cau truc du lieu GPS */
{
  struct 						
  {
    unsigned char GPSYear;
    unsigned char GPSMonth;
    unsigned char GPSDate;
    unsigned char GPSHour;
    unsigned char GPSMinute;
    unsigned char GPSSecond;
  }GPSTime;									/*!< time gps  */
  uint8_t GPSState;     		/*!< trang thai gps 1 = co tin hieu, 0 = mat tin hieu */
  float GPSLatitude;     		/*!< vi do */
	unsigned char GPSLat_area;/*Chi huong Bac/Nam (North/South)*/
  float GPSLongitude;     	/*!< kinh do */
	unsigned char GPSLon_area;/*Chi huong Dong/Tay (East/West)*/
  float GPSSpeed;     			/*!< Toc do GPS */
  float GPSDirection;      	/*!< Huong GPS 360 do */
};     			

union GPSDataStruct	GPS_Data;	//Bien luu du lieu GPS
union GPSDataStruct	GPS_Temp;	//Bien tam trong qua trinh tinh toan

////////////////////////////////////////////////////////////////////////////////////////////

#define		GPS_CTRL_NONE				0
#define		GPS_CTRL_PWR_ON			1
#define		GPS_CTRL_PWR_OFF		2
#define		GPS_CTRL_RST_ON			3
#define		GPS_CTRL_RST_OFF		4

/*
* 	Ham dieu khien phan cung module GPS
*		ControlState - Trang thai dieu khien mong muon	
*/

void GPS_Control(uint8_t	ControlState)
{
	switch(ControlState)
	{
		case	GPS_CTRL_NONE:
		break;
		
		case	GPS_CTRL_PWR_ON:
			/* Chan trans cap nguon */
			HAL_GPIO_WritePin(GPS_PWR_GPIO_Port,GPS_PWR_Pin,GPIO_PIN_RESET);		
		break;
		
		case	GPS_CTRL_PWR_OFF:
			HAL_GPIO_WritePin(GPS_PWR_GPIO_Port,GPS_PWR_Pin,GPIO_PIN_SET);
			//__HAL_UART_DISABLE_IT(&huart7, UART_IT_RXNE);
		break;
		
		case	GPS_CTRL_RST_ON:
			/* Chan reset active low */
			HAL_GPIO_WritePin(GPS_RESET_GPIO_Port,GPS_RESET_Pin,GPIO_PIN_SET);
		break;
		
		case	GPS_CTRL_RST_OFF:
			HAL_GPIO_WritePin(GPS_RESET_GPIO_Port,GPS_RESET_Pin,GPIO_PIN_RESET);
		break; 
	}
}

////////////////////////////////////////////////////////////////////////////////////////////
void GPS_Init(void)
{
	// Power GPS on
	GPS_Control(GPS_CTRL_PWR_ON);
	//HAL_GPIO_WritePin(GPS_PWR_GPIO_Port,GPS_PWR_Pin,GPIO_PIN_RESET);
	
	// Reset GPS off
	GPS_Control(GPS_CTRL_RST_OFF);
	//HAL_GPIO_WritePin(GPS_RESET_GPIO_Port,GPS_RESET_Pin,GPIO_PIN_RESET);
	
	HAL_Delay(1000);
	
//	//Chi yeu cau tra ve ban tin GNRMC
//	GPS_SendMessage(GNRMC_PACKET);
}

////////////////////////////////////////////////////////////////////////////////////////////
void GPS_SendChar (char ch)
{
	uint8_t 	buff=ch;
	while (__HAL_UART_GET_FLAG(&huart7,UART_FLAG_TC)== 0)
	{}
		HAL_UART_Transmit(&huart7,&buff,1,GPS_TIMEOUT);
}

////////////////////////////////////////////////////////////////////////////////////////////
void GPS_SendMessage(const char* s)
{
	char c;
	while ( ( c = *s++) != '\0' ) {
		GPS_SendChar(c);
	}
	//HAL_Delay(10);
}

////////////////////////////////////////////////////////////////////////////////////////////
void GPS_GetMessage(char ch)
{
	//Nhan du lieu tu module GPS qua uart
	gps_buff[gps_index] = ch;
	gps_index++;
	if(gps_index > GPS_BUFFER_SIZE) {gps_index=0;}
//	if((gps_data_buff[gps_index] == 13 && gps_buff[gps_index+1] == 10))
//	{
//		gps_data_buff[gps_index] = gps_buff[gps_index];
//		gps_index=0;
//	}
}

////////////////////////////////////////////////////////////////////////////////////////////
// Chi nhan ban tin GPRMC (L70) hoac GNRMC (L76) tu module GPS
void GPS_GetMessageRMC(char ch)
{
	gps_buff[gps_index] = ch;
	gps_index++;
	if(gps_index > GPS_BUFFER_SIZE) gps_index = GPS_BUFFER_SIZE/2;
	gps_buff[gps_index]=0;
	if(gps_index>5)
	{
		if((gps_buff[gps_index-1] == 'C')&&(gps_buff[gps_index-2] == 'M') && (gps_buff[gps_index-3] == 'R')&&
				 (gps_buff[gps_index-4] == 'N') && (gps_buff[gps_index-5] == 'G') &&(gps_buff[gps_index-6] == '$'))
			{
				gps_buff[0] = '$';gps_buff[1] = 'G';gps_buff[2] = 'N';gps_buff[3] = 'R';gps_buff[4] = 'M';gps_buff[5] = 'C';
				gps_index = 6;		
			}
//		else gps_buff[gps_index] = 0;
//	}
//	else gps_buff[gps_index] = 0;	
//	gps_flag=1;
	}

}

//////////////////////////////////////////////////////////////////////////////////////////////
//Copy ban tin GPRMC tu bo dem GPS vao bo dem xu ly du lieu
void GPS_CopyMessage(void)
{
		uint8_t i=0;
	
		//Copy du lieu vao bo dem xu ly
		while(gps_buff[i] != 13 && gps_buff[i+1] != 10)
			{
				gps_data_buff[i] = gps_buff[i];
				if(++i>= GPRMC_BUFFER_SIZE) break;
			}
			
			//gps_data_buff[i]=0;
			//memset(gps_buff,0,GPS_BUFFER_SIZE);
			//gps_buff[i]=0;
			//debug_printf("GPRMC Message (copy): %d\n", gps_data_buff);
			//HAL_Delay(1000);
}


//////////////////////////////////////////////////////////////////////////////////////////////
//Kiem tra checksum ban tin GPS, OK neu check sum dung, FAIL neu sai
//uint8_t		GPS_CheckSum()
//{
//	uint8_t		GPS_CRC = 0;
//	uint8_t		Message_CRC = 0;
//	uint8_t		i = 0;
//	
//	//Tinh checksum
//	Message_CRC = 0;
//	for(i = 1; i < GPRMC_BUFFER_SIZE; i++)
//	{
//		if(gps_data_buff[i] == '*') 
//		{
//			Message_CRC = 0xFF; //Bien tam
//			break;
//		}
//			
//		GPS_CRC ^= gps_data_buff[i];	// Toan tu XOR 2 bit: 2 bit giong nhau ->0, 2 bit khac nhau ->1
//	}
//	
//	//Ban tin khong co dau *
//	if(Message_CRC != 0xFF) return HAL_ERROR;
//	
//	//Lay gia tri checksum trong ban tin
////	Message_CRC = GetHexNumberFromString(i + 1, (char*)gps_data_buff) & 0xFF;
//	
//	//Dung checksum
//	if(Message_CRC == GPS_CRC) return HAL_OK;
//	return HAL_ERROR;
//}
//////////////////////////////////////////////////////////////////////////////////////////////
/*****************************************************************************/
/** GPRMC Message structure

 * $GPRMC,053740.000,A,2503.6319,N,12136.0099,E,2.69,79.65,100106,,,A*53
 *
 * RMC Data Format
 * Name                 Example             Units           Description
 * Message ID           $GPRMC                              RMC protocol header
 * UTC Time             053740.000                          hhmmss.sss
 * Status               A                                   A=data valid or V=data not valid
 * Latitude             2503.6319                           ddmm.mmmm
 * N/S Indicator        N                                   N=north or S=south
 * Longitude            12136.0099                          dddmm.mmmm
 * E/W Indicator        E                                   E=east or W=west
 * Speed over ground    2.69                knots           True
 * Course over ground   79.65               degrees
 * Date                 100106                              ddmmyy
 * Magnetic variation                       degrees
 * Variation sense                                          E=east or W=west (Not shown)
 * Mode                 A                                   A=autonomous, D=DGPS, E=DR
 * Checksum             *53
 * <CR> <LF>                                                End of message termination
 *
 */////////////////////////////////////////////////////////////////////////////////////
void  GPS_GNRMC_Decoder(char ch)
{
	
	uint8_t num = 0, i=0;

		//while (gps_index <GPS_BUFFER_SIZE)
		GPS_ResetData();
		gps_buff[gps_index] = ch;
		gps_index++;
		if(gps_index > GPS_BUFFER_SIZE) gps_index = GPS_BUFFER_SIZE/2;
		gps_buff[gps_index]=0;
			if(gps_index>5)
	{
			if((gps_buff[gps_index-1] == 'C')&&(gps_buff[gps_index-2] == 'M') && (gps_buff[gps_index-3] == 'R')&&
				 (gps_buff[gps_index-4] == 'N') && (gps_buff[gps_index-5] == 'G') &&(gps_buff[gps_index-6] == '$'))
//		if((gps_buff[gps_index] == '$')&&(gps_buff[gps_index+1] == 'G') && (gps_buff[gps_index+2] == 'N')&&
//				 (gps_buff[gps_index+3] == 'R') && (gps_buff[gps_index+4] == 'M') &&(gps_buff[gps_index+5] == 'C'))
		{
			gps_buff[0] = '$';gps_buff[1] = 'G';gps_buff[2] = 'N';gps_buff[3] = 'R';gps_buff[4] = 'M';gps_buff[5] = 'C';
			gps_index = 6;	
			part_number=0;
			for(num = 0; num<GPRMC_BUFFER_SIZE-6; num++)
			{
				if(gps_buff[gps_index+num] == '\0') {break;}
				if(gps_buff[gps_index+num] == ',')
				{
					if(part_number<13) part_number++;
					switch (part_number)
					{
						case 1:
							  /* UTC Time: "053740.000" hhmmss.sss */
               /* convert hours, minutes and seconds only, fractions of
                * seconds are omitted
						*/
					//if(part_number ==1)
						{
							time = 0;
							for(i = 0; gps_buff[gps_index+num+i+1] != '.'; i++)
							{
									if(gps_buff[gps_index+num+i+1] =='\0') break;   
									if(gps_buff[gps_index+num+i+1] == ',') break;
									time = (gps_buff[gps_index+num+i+1]-'0') + time*10;
							}
							hour = time/10000+7;
							minute = time/100%100;
							second = time%100;
							if(hour >= 24) hour = hour - 24;
 						  GPS_Data.GPSTime.GPSHour = hour;
							GPS_Data.GPSTime.GPSMinute = minute;
							GPS_Data.GPSTime.GPSSecond = second;
							break;
						}
						
						case 2:
						{
							// A indicates that it has been positioned, GPS data is valid
							// V indicates that there is no positioning, GPS data is invalid
							
							if(gps_buff[gps_index+num+1] == 'A') // Co song GPS
							{
								state = 1;
								GPS_Data.GPSState = state;
							} 
							else //Khong co song GPS
							{ 
								state = 0;
								GPS_Data.GPSState = state;
							}	
							break;
						}
						
						case 3:/* Latitude: "2503.6319" ddmm.mmmm */						
						{
							if(state ==1)
							{
								latitude=0;
								for(i = 0; gps_buff[gps_index+num+i+1] != ','; i++)
								{
										if(gps_buff[gps_index+num+i+1] =='\0') break;   
	//									if(gps_buff[gps_index+num+i+1] == '.') break;
										latitude = (gps_buff[gps_index+num+i+1]-'0') + latitude*10;
								}
								lat_degree = latitude/10000000;
								lat_minute = latitude/100000 - lat_degree*100;
								lat_second = latitude - lat_degree*10000000 - lat_minute*100000;
								GPS_Data.GPSLatitude = latitude;
								break;
							}
							if(state == 0){latitude='-';break;}
						}							
													
						case 4: /* North/South Indicator: "N" */
						{
							if(state ==1)
							{
								lat_area=0;
								lat_area = gps_buff[gps_index+num+1];
								GPS_Data.GPSLat_area = lat_area;
								break;
							}
							if(state == 0){lat_area='-';break;}							
						}
						
						case 5: /* Longitude: "12136.0099" dddmm.mmmm */
						{
							if(state ==1)
							{
								longitude=0;
								for(i = 0; gps_buff[gps_index+num+i+1] != ','; i++)
								{
										if(gps_buff[gps_index+num+i+1] =='\0') break;   
	//									if(gps_buff[gps_index+num+i+1] == ',') break;
										longitude = (gps_buff[gps_index+num+i+1]-'0') + longitude*10;
								}
								lon_degree = longitude/10000000;
								lon_minute = longitude/100000 - lon_degree*100;
								lon_second = longitude - lon_degree*10000000 - lon_minute*100000;
								GPS_Data.GPSLongitude = longitude;
								break;
							}
							if(state == 0){longitude='-';break;}	
						}
						
						case 6: /* East/West Indicator: "E" */
						{
							if(state ==1)
							{
								lon_area=0;
								lon_area = gps_buff[gps_index+num+1];
								GPS_Data.GPSLat_area = lon_area;
								break;
							}
							if(state == 0){lon_area='-';break;}	
						}
						
						case 7: /* Speed over ground: "2.69" */
						{
							break;
						}
						case 8: /* Course over ground: "79.65" */
						{
							break;
						}
						case 9:  /* Date: "100106" ddmmyy*/
						{
//							if(state ==1)
//							{
								day = 0;
								for(i = 0; i <6; i++)
								{
										if(gps_buff[gps_index+num+i+1] =='\0') break;   
										if(gps_buff[gps_index+num+i+1] == ',') break;
										day = (gps_buff[gps_index+num+i+1]-'0') + day*10;
								}
								date = day/10000;
								if (hour>=24) date = date + 1;
								month = day/100%100;
								year = day%100;
								GPS_Data.GPSTime.GPSDate = date;
								GPS_Data.GPSTime.GPSMonth = month;
								GPS_Data.GPSTime.GPSYear = year;
								break;
//							}
//							if(state == 0){day='-';break;}	
						}
						
						case 10: /* Magnetic variation: "" */
						{
							break;
						}
						
						case 11: /* Magnetic variation sense: "" */
						{
							break;
						}
						
						case 12: /* Mode: A=autonomous, D=DGPS, E=DR */
						{
							break;
						}
					}
				}
			}
		}
		else gps_buff[gps_index] = 0;
	}
	
}

////////////////////////////////////////////////////////////////////////////////////
/*****************************************************************************/
/**
  * @brief:  	Reset du lieu GPS
  * @param:  
  * @retval:
  *	@author:	
  *	@created:	
  */
void	GPS_ResetData(void)
{
	GPS_Data.GPSLongitude = 0;
	GPS_Data.GPSLatitude = 0;
	
	GPS_Data.GPSTime.GPSYear = 0;
	GPS_Data.GPSTime.GPSMonth = 0;
	GPS_Data.GPSTime.GPSDate = 0;
	GPS_Data.GPSTime.GPSHour = 0;
	GPS_Data.GPSTime.GPSMinute = 0;
	GPS_Data.GPSTime.GPSSecond = 0;
	
	GPS_Data.GPSSpeed = 0;
//	GPS_Data.Course = 0;
//	
//	GPS_Data.Valid  = INVALID;
//	GPS_Data.HasNewData  = 0;
}


