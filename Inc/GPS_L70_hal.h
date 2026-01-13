#ifndef __GPSL70_H
#define __GPSL70_H
#include "stm32f4xx_hal.h"

//GPS L70 connect to UART7 - 115200bps
//GPS_RX - UART7_TX (PE8)
//GPS_TX - UART7_RX (PE7)
//GPS_RESET - PG0
//GPS_PWR- PG1

// GPS HAL
#define GPS_USART_PORT                  USART7 // Port connected to the GPS

// Size constants
#define GPS_BUFFER_SIZE                 500  // Size of GPS buffer
#define GPRMC_BUFFER_SIZE								70	// Size of GPRMC message buffer = 68 (not include <CR><LF> )
// $GPRMC,013732.000,A,3150.7238,N,11711.7278,E,0.00,0.00,220413,,,A*68<CR><LF>
#define GPS_TIMEOUT											100

#define RMC_MID         0
#define RMC_UTC         1
#define RMC_STS         2
#define RMC_LAT         3
#define RMC_LAT_NS      4
#define RMC_LON         5
#define RMC_LON_EW      6
#define RMC_SOG         7
#define RMC_COG         8
#define RMC_DAT         9 
#define RMC_MAV         10
#define RMC_MAV_EW      11
#define RMC_MOD         12

// GPS commands

// Request GPRMC (L70) / GNRMC(L76) messages
#define RMC_PACKET	    							"$PMTK314,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0*29<CR><LF>"
// MTK messagess ->Handled
#define PMTK_PACKET	    								"$PMTK001,314,3*36<CR><LF>"
// Set NMEA baud rate 9600bps
#define SET_BAUDRATE_9600     					"$PMTK251,9600*"
// Set NMEA baud rate 115200bps
#define SET_BAUDRATE_115200   					"$PMTK251,115200*"
// Set NMEA baud rate 38400bps
#define SET_BAUDRATE_38400    					"$PMTK251,38400*"


//// MTK test packet (MTK should respond with "$PMTK001,0,3*30")
//#define PMTK_TEST                       "$PMTK000*"
//// Enable all supported NMEA sentences
//#define PMTK_SET_NMEA_OUTPUT_ALLDATA    "$PMTK314,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,0*"
// Efficient NMEA sentences (no GLL and VTG sentences)
//#define PMTK_SET_NMEA_OUTPUT_EFFICIENT  "$PMTK314,0,1,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,0*"

//// Hot start the GPS module
//#define PMTK_CMD_HOT_START              "$PMTK101*"
//// Enter standby mode
//#define PMTK_CMD_STANDBY_MODE           "$PMTK161,0*"
//// Enable AIC multi-tone Active Interference Cancellation in cost of +1mA consumption
//#define PMTK_SET_AIC_ENABLED            "$PMTK286,1*"
//// Disable the speed threshold for static navigation (MT333x)
//// that mode useful for high speed applications
//#define PMTK_API_SET_STATIC_NAV_THD_OFF "$PMTK386,0*"
//// Enable EASY function (MT333x)
//#define PMTK_EASY_ENABLE                "$PMTK869,1,1*"
//// Disable EASY function (MT333x)
//#define PMTK_EASY_DISABLE               "$PMTK869,1,0*"
//// Disable periodic mode
//#define PMTK_SET_PERIODIC_MODE_NORMAL   "$PMTK225,0*"




// Public variables
//extern uint16_t GPS_buf_cntr;                      // Number of actual bytes in GPS buffer
//extern uint8_t GPS_buf[];                          // Buffer for GPS data
//extern bool GPS_new_data;                          // TRUE if received new GPS packet
//extern bool GPS_parsed;                            // TRUE if GPS packets was parsed

/** Status of RMC sentence */
typedef enum
{
   GPS_RMC_DATA_INVALID = 0,
   GPS_RMC_DATA_VALID = 1
} gps_rmc_data_status;

// Function prototypes
void GPS_Control(uint8_t ControlState);
void GPS_Init(void);

void GPS_SendChar (char ch);
void GPS_SendMessage(const char* s);

void GPS_GetMessage(char ch);
void GPS_GetMessageRMC(char ch);

void GPS_CopyMessage(void);
void GPS_GNRMC_Decoder(char ch);
void GPS_ResetData(void);
//static int GetMessageFeilds(unsigned char **message_feildls, unsigned char *msg, unsigned char separate_char, int max_feild_get);
//static void  NMEA_GPRMC_Decoder(GPS_Data *gps_data, String data);
//static float gps_convert_lon_to_float(unsigned char *lon_str, unsigned char *WE);
//static float gps_convert_lat_to_float(unsigned char *lon_str, unsigned char *NS);


#endif	

