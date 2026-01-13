#include "stm32f4xx_hal.h"
#include "MPU6050_hal.h"
#include "string.h"

//IMU MPU6050 connect to UART2 - 115200bps
//UART2_TX (PA2) - IMU_RX
//UART2_RX (PA3)- IMU_TX


unsigned char rec_buff[11], imu_buff[11],imu_data[11], imu_counter=0;
unsigned char imu_rx_flag;

float accel_x, accel_y,accel_z;
float gyro_x, gyro_y,gyro_z;
float angle_x, angle_y,angle_z;
float T_accel, T_gyro,T_angle;

////////////////////////////////////////////////////////////////////////////////
// Receice Data from UART and save to Receice buffer
void IMU_ReceiceData(char ch)
{
	rec_buff[imu_counter] = ch;  
  if(imu_counter == 0 && rec_buff[0] != 0x55) return;
	imu_counter++; 
	if(imu_counter==11) 
	{ 
		 memcpy(imu_buff,rec_buff,11);
		 imu_counter=0; 
		 imu_rx_flag=1;
	}       
}

////////////////////////////////////////////////////////////////////////////////
// Read Single Data: Accelerometer
void IMU_ReadAccelerometer(void)
{
	if(imu_rx_flag)
	{  
		 memcpy(imu_data,imu_buff,11);
		 imu_rx_flag=0;
		 if(imu_buff[0]==0x55)       
		 {  
				switch(imu_buff[1])
				{
					 case 0x51: 
							accel_x = ((short)(imu_data[3]<<8 | imu_data[2]))/32768.0*16;     
							accel_y = ((short)(imu_data[5]<<8 | imu_data[4]))/32768.0*16;      
							accel_z = ((short)(imu_data[7]<<8 | imu_data[6]))/32768.0*16;  
							break;
					 case 0x52:   
							break;
					 case 0x53:    
							break;
					 default:  break;
				}
		 }     
	}
}

////////////////////////////////////////////////////////////////////////////////
// Read Single Data: Gyroscope
void IMU_ReadGyroscope(void)
{
	if(imu_rx_flag)
	{  
		 memcpy(imu_data,imu_buff,11);
		 imu_rx_flag=0;
		 if(imu_buff[0]==0x55)       
		 {  
				switch(imu_buff[1])
				{
					 case 0x51:      
							break;
					 case 0x52:
							gyro_x = ((short)(imu_data[3]<<8| imu_data[2]))/32768.0*2000;      
							gyro_y = ((short)(imu_data[5]<<8| imu_data[4]))/32768.0*2000;      
							gyro_z = ((short)(imu_data[7]<<8| imu_data[6]))/32768.0*2000;
							break;
					 case 0x53:  
							break;
					 default:  break;
				}
		 }     
	}
}

////////////////////////////////////////////////////////////////////////////////
// Read Single Data: Angle
void IMU_ReadAngle(void)
{
	if(imu_rx_flag)
	{  
		 memcpy(imu_data,imu_buff,11);
		 imu_rx_flag=0;
		 if(imu_buff[0]==0x55)       
		 {  
				switch(imu_buff[1])
				{
					 case 0x51:   
							break;
					 case 0x52:
							break;
					 case 0x53: 
							angle_x = ((short)(imu_data[3]<<8| imu_data[2]))/32768.0*180;   
							angle_y = ((short)(imu_data[5]<<8| imu_data[4]))/32768.0*180;   
							angle_z = ((short)(imu_data[7]<<8| imu_data[6]))/32768.0*180;   
							break;
					 default:  break;
				}
		 }     
	}
}

////////////////////////////////////////////////////////////////////////////////
// Read Single Data: Temperature
void IMU_ReadTemperature(void)
{
	if(imu_rx_flag)
	{  
		 memcpy(imu_data,imu_buff,11);
		 imu_rx_flag=0;
		 if(imu_buff[0]==0x55)       
		 {  
				switch(imu_buff[1])
				{
					 case 0x51: 
							T_accel = ((short)(imu_data[9]<<8 | imu_data[8]))/340.0+36.25;      
							break;
					 case 0x52:   
							T_gyro = ((short)(imu_data[9]<<8| imu_data[8]))/340.0+36.25;      
							break;
					 case 0x53:  
							T_angle = ((short)(imu_data[9]<<8| imu_data[8]))/340.0+36.25;   
							break;
					 default:  break;
				}
		 }     
	}
}

////////////////////////////////////////////////////////////////////////////////
// Read All Data: Accelerometer, Gyroscope, Angle and Temperature
void IMU_ReadAll(void)
{
	if(imu_rx_flag)
	{  
		 memcpy(imu_data,imu_buff,11);
		 imu_rx_flag=0;
		 if(imu_buff[0]==0x55)       
		 {  
				switch(imu_buff[1])
				{
					 case 0x51: 
							accel_x = ((short)(imu_data[3]<<8 | imu_data[2]))/32768.0*16;     
							accel_y = ((short)(imu_data[5]<<8 | imu_data[4]))/32768.0*16;      
							accel_z = ((short)(imu_data[7]<<8 | imu_data[6]))/32768.0*16;      
							T_accel = ((short)(imu_data[9]<<8 | imu_data[8]))/340.0+36.25;      
							break;
					 case 0x52:
							gyro_x = ((short)(imu_data[3]<<8| imu_data[2]))/32768.0*2000;      
							gyro_y = ((short)(imu_data[5]<<8| imu_data[4]))/32768.0*2000;      
							gyro_z = ((short)(imu_data[7]<<8| imu_data[6]))/32768.0*2000;     
							T_gyro = ((short)(imu_data[9]<<8| imu_data[8]))/340.0+36.25;      
							break;
					 case 0x53: 
							angle_x = ((short)(imu_data[3]<<8| imu_data[2]))/32768.0*180;   
							angle_y = ((short)(imu_data[5]<<8| imu_data[4]))/32768.0*180;   
							angle_z = ((short)(imu_data[7]<<8| imu_data[6]))/32768.0*180;   
							T_angle = ((short)(imu_data[9]<<8| imu_data[8]))/340.0+36.25;   
							break;
					 default:  break;
				}
		 }     
	}
}

