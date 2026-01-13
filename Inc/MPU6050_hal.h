#ifndef __MPU6050_H
#define __MPU6050_H
#include "stm32f4xx_hal.h"

//IMU MPU6050 connect to UART3 - 115200bps
//UART3_TX (PB10) - IMU_RX
//UART3_RX (PB11)- IMU_TX

void IMU_ReceiceData(char ch);
void IMU_ReadAccelerometer(void);
void IMU_ReadGyroscope(void);
void IMU_ReadAngle(void);
void IMU_ReadTemperature(void);
void IMU_ReadAll(void);

#endif

