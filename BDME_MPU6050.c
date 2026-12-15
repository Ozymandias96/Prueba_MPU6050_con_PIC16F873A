#include "BDME_MPU6050.h"

void BDME_Initialize(uint8_t devAddr) {
	I2C_Master_Begin();
	
	BDME_SetClockSource(devAddr, MPU6050_CLOCK_PLL_XGYRO);
	BDME_SetFullScaleGyroRange(devAddr, MPU6050_GYRO_FS_250);
	BDME_SetFullScaleAccelRange(devAddr, MPU6050_ACCEL_FS_2);
	BDME_SetSleepEnabled(devAddr, 0); // thanks to Jack Elston for pointing this one out!
}

void BDME_SetClockSource(uint8_t devAddr, uint8_t source) {
	I2C_Master_WriteBits(devAddr, MPU6050_RA_PWR_MGMT_1, MPU6050_PWR1_CLKSEL_BIT, MPU6050_PWR1_CLKSEL_LENGTH, source);
}

void BDME_SetFullScaleGyroRange(uint8_t devAddr, uint8_t range) {
	I2C_Master_WriteBits(devAddr, MPU6050_RA_GYRO_CONFIG, MPU6050_GCONFIG_FS_SEL_BIT, MPU6050_GCONFIG_FS_SEL_LENGTH, range);
}

void BDME_SetFullScaleAccelRange(uint8_t devAddr, uint8_t range) {
	I2C_Master_WriteBits(devAddr, MPU6050_RA_ACCEL_CONFIG, MPU6050_ACONFIG_AFS_SEL_BIT, MPU6050_ACONFIG_AFS_SEL_LENGTH, range);
}

void BDME_SetSleepEnabled(uint8_t devAddr, uint8_t enabled) {
	I2C_Master_WriteBit(devAddr, MPU6050_RA_PWR_MGMT_1, MPU6050_PWR1_SLEEP_BIT, enabled);
}

uint8_t BDME_TestConnection(uint8_t devAddr) {
	return BDME_GetDeviceID(devAddr) == 0x34;
}

uint8_t BDME_GetDeviceID(uint8_t devAddr) {
	I2C_Master_ReadBits(devAddr, MPU6050_RA_WHO_AM_I, MPU6050_WHO_AM_I_BIT, MPU6050_WHO_AM_I_LENGTH, buffer);
	return buffer[0];
}

uint8_t BDME_Raw6Motion(uint8_t devAddr, int16_t* ax, int16_t* ay, int16_t* az, int16_t* gx, int16_t* gy, int16_t* gz) {
	uint8_t state = I2C_Master_ReadBytes(devAddr, MPU6050_RA_ACCEL_XOUT_H, 14, buffer);
	*ax = (((int16_t)buffer[0]) << 8) | buffer[1];
	*ay = (((int16_t)buffer[2]) << 8) | buffer[3];
	*az = (((int16_t)buffer[4]) << 8) | buffer[5];
	*gx = (((int16_t)buffer[8]) << 8) | buffer[9];
	*gy = (((int16_t)buffer[10]) << 8) | buffer[11];
	*gz = (((int16_t)buffer[12]) << 8) | buffer[13];
    return state;
}
