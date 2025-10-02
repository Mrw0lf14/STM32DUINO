#include <Arduino.h>
#include "Accelerometer.h"

#define read_lis3d_address						0x31
#define write_lis3d_address						0x30

#define fail_cnt_treshold						20

#define LIS3DH_CTRL_REG0						0x1e
#define LIS3DH_TEMP_CFG_REG						0x1f
#define LIS3DH_CTRL_REG1						0x20
#define LIS3DH_CTRL_REG2						0x21
#define LIS3DH_CTRL_REG3						0x22
#define LIS3DH_CTRL_REG4						0x23
#define LIS3DH_CTRL_REG5						0x24
#define LIS3DH_CTRL_REG6						0x25
#define LIS3DH_FIFO_CTRL_REG					0x2e
#define LIS3DH_REFERENCE_REG					0x26
#define LIS3DH_INT1_CFG							0x30
#define LIS3DH_INT1_THS							0x32
#define LIS3DH_INT1_DURATION					0x33
#define LIS3DH_CLICK_CFG						0x38
#define LIS3DH_CLICK_THS						0x3a
#define LIS3DH_TIME_LIMIT						0x3b
#define LIS3DH_TIME_LATENCY						0x3c
#define LIS3DH_TIME_WINDOW						0x3d

#define Xen										0x1
#define Yen										0x2
#define Zen										0x4
#define ODR_200_Hz								0x50
#define SDO_PU_DISC								0x80
#define SCALE_2G								0x00
#define SCALE_4G								0x10
#define SCALE_8G								0x20
#define SCALE_16G								0x30
#define HR										0x08

uint8_t acceleration[6];

I2CResult write_byte(uint8_t reg_address, uint8_t data){
	uint32_t cnt = i2c_wait_cnt;
	I2C2->CR1 |= I2C_CR1_PE;
	I2C2->CR1 |= I2C_CR1_START;
	while (!(I2C2->SR1 & I2C_SR1_SB)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	(void) I2C2->SR1;
	I2C2->DR = write_lis3d_address;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_ADDR)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	(void) I2C2->SR1;
	(void) I2C2->SR2;
	I2C2->DR = reg_address;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_BTF)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	I2C2->DR = data;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_BTF)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	I2C2->CR1 |= I2C_CR1_STOP;
	return OK;
}

I2CResult read_byte(uint8_t reg_address, uint8_t * data){
	uint32_t cnt = i2c_wait_cnt;
	I2C2->CR1 |= I2C_CR1_PE;
	I2C2->CR1 |= I2C_CR1_START;
	while (!(I2C2->SR1 & I2C_SR1_SB)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	(void) I2C2->SR1;
	I2C2->DR = write_lis3d_address;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_ADDR)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	(void) I2C2->SR1;
	(void) I2C2->SR2;
	I2C2->DR = reg_address;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_BTF)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	I2C2->CR1 |= I2C_CR1_START;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_SB)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	(void) I2C2->SR1;
	I2C2->DR = read_lis3d_address;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_ADDR)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	(void) I2C2->SR1;
	(void) I2C2->SR2;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_RXNE)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	* data = I2C2->DR;
	I2C2->CR1 |= I2C_CR1_STOP;
	return OK;
}

I2CResult Accelerometer::raw_read_acceleration(){
	uint32_t cnt = i2c_wait_cnt;
	I2C2->CR1 |= I2C_CR1_PE;
	I2C2->CR1 |= I2C_CR1_START;
	while (!(I2C2->SR1 & I2C_SR1_SB)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	(void) I2C2->SR1;
	I2C2->DR = write_lis3d_address;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_ADDR)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	(void) I2C2->SR1;
	(void) I2C2->SR2;
	I2C2->DR = (0x28 | 0x80);
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_BTF)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	I2C2->CR1 |= I2C_CR1_START;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_SB)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	(void) I2C2->SR1;
	I2C2->DR = read_lis3d_address;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_ADDR)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	(void) I2C2->SR1;
	(void) I2C2->SR2;
	I2C2->CR1 |= I2C_CR1_ACK;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_RXNE)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	acceleration[0] = I2C2->DR;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_RXNE)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	acceleration[1] = I2C2->DR;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_RXNE)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	acceleration[2] = I2C2->DR;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_RXNE)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	acceleration[3] = I2C2->DR;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_RXNE)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	acceleration[4] = I2C2->DR;
	I2C2->CR1 &= ~I2C_CR1_ACK;
	cnt = i2c_wait_cnt;
	while (!(I2C2->SR1 & I2C_SR1_RXNE)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	acceleration[5] = I2C2->DR;
	I2C2->CR1 |= I2C_CR1_STOP;
	return OK;
}

void Accelerometer::read_acceleration(){
	if (this->raw_read_acceleration() == FAIL){
		if (this->fail_cnt++ > fail_cnt_treshold){
			this->sensor_init();
			this->fail_cnt = 0;
		}
	}
	else{
		this->fail_cnt = 0;
	}
	this->acc_x = (int16_t)((uint16_t)acceleration[0] | ((uint16_t)acceleration[1] << 8));
	this->acc_y = (int16_t)((uint16_t)acceleration[2] | ((uint16_t)acceleration[3] << 8));
	this->acc_z = (int16_t)((uint16_t)acceleration[4] | ((uint16_t)acceleration[5] << 8));
}

void Accelerometer::sensor_init(){
	//disconnect internal sd0/sa0 pull-up resistor
	write_byte(LIS3DH_CTRL_REG0, (SDO_PU_DISC | 0x10));	
	//XYZ axis enable, select output data rate 200 Hz
	write_byte(LIS3DH_CTRL_REG1, (ODR_200_Hz | Xen | Yen | Zen));
	write_byte(LIS3DH_CTRL_REG2, 0x00);
	write_byte(LIS3DH_CTRL_REG3, 0x00);
	switch(this->range){
		case RANGE_4G:
			write_byte(LIS3DH_CTRL_REG4, (SCALE_4G | HR));
			break;
		case RANGE_8G:
			write_byte(LIS3DH_CTRL_REG4, (SCALE_8G | HR));
			break;
		case RANGE_16G:
			write_byte(LIS3DH_CTRL_REG4, (SCALE_16G | HR));
			break;
		case RANGE_2G:	
		default:
			write_byte(LIS3DH_CTRL_REG4, (SCALE_2G | HR));
			break;
	}
	//write_byte(LIS3DH_CTRL_REG4, ((this->range) | HR));
	write_byte(LIS3DH_CTRL_REG5, 0x00);
	write_byte(LIS3DH_CTRL_REG6, 0x00);	
	write_byte(LIS3DH_REFERENCE_REG, 0x00);
	write_byte(LIS3DH_FIFO_CTRL_REG, 0x00);
	write_byte(LIS3DH_INT1_CFG, 0x00);	
	write_byte(LIS3DH_INT1_THS, 0x00);	
	write_byte(LIS3DH_INT1_DURATION, 0x00);
	write_byte(LIS3DH_CLICK_CFG, 0x00);	
	write_byte(LIS3DH_CLICK_THS, 0x00);	
	write_byte(LIS3DH_TIME_LIMIT, 0x00);	
	write_byte(LIS3DH_TIME_LATENCY, 0x00);	
	write_byte(LIS3DH_TIME_WINDOW, 0x00);
}

void Accelerometer::init(acc_range_t range){
	this->range = range;
	this->fail_cnt = 0;
	redlib_i2c_init();
	this->sensor_init();
}

float Accelerometer::get_x_acceleration(){
	float result;
	read_acceleration();
	
	switch(this->range){
		case RANGE_4G:
			result = (float)(this->acc_x) / 7840;
			break;
		case RANGE_8G:
			result = (float)(this->acc_x) / 3883;
			break;
		case RANGE_16G:
			result = (float)(this->acc_x) / 1280;
			break;
		case RANGE_2G:
		default:
			result = (float)(this->acc_x) / 15987;
			break;
	}
	return result;
}

float Accelerometer::get_y_acceleration(){
	float result;
	read_acceleration();
	
	switch(this->range){
		case RANGE_4G:
			result = (float)(this->acc_y) / 7840;
			break;
		case RANGE_8G:
			result = (float)(this->acc_y) / 3883;
			break;
		case RANGE_16G:
			result = (float)(this->acc_y) / 1280;
			break;
		case RANGE_2G:
		default:
			result = (float)(this->acc_y) / 15987;
			break;
	}
	return result;
}

float Accelerometer::get_z_acceleration(){
	float result;
	read_acceleration();
	
	switch(this->range){
		case RANGE_4G:
			result = (float)(this->acc_z) / 7840;
			break;
		case RANGE_8G:
			result = (float)(this->acc_z) / 3883;
			break;
		case RANGE_16G:
			result = (float)(this->acc_z) / 1280;
			break;
		case RANGE_2G:
		default:
			result = (float)(this->acc_z) / 15987;
			break;
	}
	return result;
}

int16_t Accelerometer::get_x_angle(void){
	int16_t result;
	read_acceleration();
	
	switch(this->range){
		case RANGE_4G:
			result = (int16_t)(360.0 * this->acc_x / 32768);
			break;
		case RANGE_8G:
			result = (int16_t)(360.0 * this->acc_x / 16300);
			break;
		case RANGE_16G:
			result = (int16_t)(360.0 * this->acc_x / 5500);
			break;
		case RANGE_2G:
		default:
			result = (int16_t)(360.0 * this->acc_x / 65536);
			break;
	}
	return result;
}

int16_t Accelerometer::get_y_angle(void){
	int16_t result;
	read_acceleration();
	
	switch(this->range){
		case RANGE_4G:
			result = (int16_t)(360.0 * this->acc_y / 32768);
			break;
		case RANGE_8G:
			result = (int16_t)(360.0 * this->acc_y / 16300);
			break;
		case RANGE_16G:
			result = (int16_t)(360.0 * this->acc_y / 5500);
			break;
		case RANGE_2G:
		default:
			result = (int16_t)(360.0 * this->acc_y / 65536);
			break;
	}
	return result;
}

int16_t Accelerometer::get_z_angle(void){
	int16_t result;
	read_acceleration();
	
	switch(this->range){
		case RANGE_4G:
			result = (int16_t)(360.0 * this->acc_z / 32768);
			break;
		case RANGE_8G:
			result = (int16_t)(360.0 * this->acc_z / 16300);
			break;
		case RANGE_16G:
			result = (int16_t)(360.0 * this->acc_z / 5500);
			break;
		case RANGE_2G:
		default:
			result = (int16_t)(360.0 * this->acc_z / 65536);
			break;
	}
	return result;
}
