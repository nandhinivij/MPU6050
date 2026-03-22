#define MPU6050 (0X68<<1)
#define WHO_AM_I 0X75
#define TEMP_H 0X41
#define TEMP_L 0X42
#define GYRO_CONFIG 0X1B
#define ACCEL_CONFIG 0X1C
#define ACCEL_XOUT_H 0X3B
#define GYRO_XOUT_H 0X43
#define SIGNAL_PATH_RESET 0X68
#define PWR_MGMT_1 0x6B

//uint8_t reset = 0x07;
//uint8_t wakeup = 0x00;

// acceleromter
HAL_StatusTypeDef MPU6050_accel_read(I2C_HandleTypeDef *hi2c,int16_t* accel_x_data, int16_t* accel_y_data, int16_t* accel_z_data)
{
	uint8_t accel_data[6];
	if(hi2c == NULL || accel_x_data == NULL ||accel_y_data == NULL ||accel_z_data == NULL )
	{
		return HAL_ERROR;
	}
	if(HAL_I2C_Mem_Read(hi2c, MPU6050,ACCEL_XOUT_H,I2C_MEMADD_SIZE_8BIT,accel_data,6,HAL_MAX_DELAY)!= HAL_OK)
	{
		return HAL_ERROR;
	}
	*accel_x_data = (accel_data[0] <<8) | accel_data[1];
	*accel_y_data = (accel_data[2] <<8) | accel_data[3];
	*accel_z_data = (accel_data[4] <<8) | accel_data[5];
	
	
	return HAL_OK;
}
//gyroscope
HAL_StatusTypeDef MPU6050_gyro_read(I2C_HandleTypeDef *hi2c,int16_t* gyro_x_data, int16_t* gyro_y_data, int16_t* gyro_z_data)
{
	uint8_t gyro_data[6];
	if(hi2c == NULL || gyro_x_data == NULL ||gyro_y_data == NULL ||gyro_z_data == NULL )
	{
		return HAL_ERROR;
	}
	if(HAL_I2C_Mem_Read(hi2c, MPU6050,GYRO_XOUT_H,I2C_MEMADD_SIZE_8BIT,gyro_data,6,HAL_MAX_DELAY)!= HAL_OK)
	{
		return HAL_ERROR;
	}
	*gyro_x_data = (gyro_data[0] <<8) | gyro_data[1];
	*gyro_y_data = (gyro_data[2] <<8) | gyro_data[3];
	*gyro_z_data = (gyro_data[4] <<8) | gyro_data[5];
	
	
	return HAL_OK;
}
// temperature
HAL_StatusTypeDef MPU6050_temp_read(I2C_HandleTypeDef *hi2c, float* temp)
{
	uint8_t temp_data[2];
	int16_t raw_temp;
	if(hi2c == NULL || temp == NULL)
	{
		return HAL_ERROR;
	}
	if(HAL_I2C_Mem_Read(hi2c, MPU6050,TEMP_H,I2C_MEMADD_SIZE_8BIT,temp_data,2,HAL_MAX_DELAY)!= HAL_OK)
	{
		return HAL_ERROR;
	}
	raw_temp = (temp_data[0] <<8) | temp_data[1];
	*temp = (raw_temp/340.0f) + 36.53f;
	
	
	return HAL_OK;
}
//is device ready
HAL_StatusTypeDef isdevice_ready(I2C_HandleTypeDef *hi2c,uint8_t *data)
{
	 if(data == NULL || hi2c == NULL )
	 {
        return HAL_ERROR;
	 }
	
	if(HAL_I2C_Mem_Read(hi2c, MPU6050,WHO_AM_I,I2C_MEMADD_SIZE_8BIT,data,1,HAL_MAX_DELAY)!= HAL_OK)
	{
		return HAL_ERROR;
	}
	
	return HAL_OK;
}
//sensor_reset
static HAL_StatusTypeDef sensor_reset(I2C_HandleTypeDef *hi2c,uint8_t reg, uint8_t* reset)
{
	return HAL_I2C_Mem_Write(hi2c, MPU6050,reg,I2C_MEMADD_SIZE_8BIT,reset,1,HAL_MAX_DELAY);
}
//check _ sensor
static HAL_StatusTypeDef check_sensor(I2C_HandleTypeDef *hi2c,uint8_t reg, uint8_t* wakeup)
{
	return HAL_I2C_Mem_Write(hi2c, MPU6050,reg,I2C_MEMADD_SIZE_8BIT,wakeup,1,HAL_MAX_DELAY);
}

