#include <Arduino.h>
#include <Color.h>

#define BH1749

#define ILS29125_WRITE_ADDR		0x88
#define ILS29125_READ_ADDR		0x89

#define BH1749_WRITE_ADDR		0x70
#define BH1749_READ_ADDR		0x71

#ifdef BH1749
	#define DEVICE_READ_ADDR		BH1749_READ_ADDR
	#define DEVICE_WRITE_ADDR		BH1749_WRITE_ADDR
#else
	#define DEVICE_READ_ADDR		ILS29125_READ_ADDR
	#define DEVICE_WRITE_ADDR		ILS29125_WRITE_ADDR
#endif

#define fail_cnt_treshold		20
#define null_fail_cnt_treshold	20
	
Color::Color(){
	this->R = 0;
	this->G = 0;
	this->B = 0;
	this->initColor();
}

uint16_t Color::get_R(){
	this->read_grb();
	return this->R;
}

uint16_t Color::get_G(){
	this->read_grb();
	return this->G;
}

uint16_t Color::get_B(){
	this->read_grb();
	return this->B;
}

I2CResult Color::write_byte(uint8_t reg_address, uint8_t data){
	uint32_t cnt = i2c_wait_cnt;
	I2C2->CR1 |= I2C_CR1_PE;
	I2C2->CR1 |= I2C_CR1_START;
	while (!(I2C2->SR1 & I2C_SR1_SB)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	(void) I2C2->SR1;
	I2C2->DR = DEVICE_WRITE_ADDR;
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

I2CResult Color::read_byte(uint8_t reg_address, uint8_t * data){
	uint32_t cnt = i2c_wait_cnt;
	I2C2->CR1 |= I2C_CR1_PE;
	I2C2->CR1 |= I2C_CR1_START;
	while (!(I2C2->SR1 & I2C_SR1_SB)){
		if (cnt-- == 0){
			return FAIL;
		}
	}
	(void) I2C2->SR1;
	I2C2->DR = DEVICE_WRITE_ADDR;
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
	I2C2->DR = DEVICE_READ_ADDR;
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

#ifdef BH1749
	I2CResult Color::raw_read_grb(){
		uint8_t result;
		if (this->read_byte(0x50, &result) == OK){
			this->grb[2] = result;
			if (this->read_byte(0x51, &result) == OK){
				this->grb[3] = result;
				if (this->read_byte(0x52, &result) == OK){
					this->grb[0] = result;
					if (this->read_byte(0x53, &result) == OK){
						this->grb[1] = result;
						if (this->read_byte(0x54, &result) == OK){
							this->grb[4] = result;
							if (this->read_byte(0x55, &result) == OK){
								this->grb[5] = result;
								return OK;
							}
						}
					}
				}
			}
		}
		return FAIL;
		/*uint32_t cnt = i2c_wait_cnt;
		I2C2->CR1 |= I2C_CR1_PE;
		I2C2->CR1 |= I2C_CR1_START;
		while (!(I2C2->SR1 & I2C_SR1_SB)){
			if (cnt-- == 0){
				return FAIL;
			}
		}
		(void) I2C2->SR1;
		I2C2->DR = DEVICE_WRITE_ADDR;
		cnt = i2c_wait_cnt;
		while (!(I2C2->SR1 & I2C_SR1_ADDR)){
			if (cnt-- == 0){
				return FAIL;
			}
		}
		(void) I2C2->SR1;
		(void) I2C2->SR2;
		I2C2->DR = 0x50;	//red data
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
		I2C2->DR = DEVICE_READ_ADDR;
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
		this->grb[2] = I2C2->DR;
		I2C2->CR1 |= I2C_CR1_ACK;
		cnt = i2c_wait_cnt;
		while (!(I2C2->SR1 & I2C_SR1_RXNE)){
			if (cnt-- == 0){
				return FAIL;
			}
		}
		this->grb[3] = I2C2->DR;
		cnt = i2c_wait_cnt;
		while (!(I2C2->SR1 & I2C_SR1_RXNE)){
			if (cnt-- == 0){
				return FAIL;
			}
		}
		this->grb[0] = I2C2->DR;
		cnt = i2c_wait_cnt;
		while (!(I2C2->SR1 & I2C_SR1_RXNE)){
			if (cnt-- == 0){
				return FAIL;
			}
		}
		this->grb[1] = I2C2->DR;
		cnt = i2c_wait_cnt;
		while (!(I2C2->SR1 & I2C_SR1_RXNE)){
			if (cnt-- == 0){
				return FAIL;
			}
		}
		this->grb[4] = I2C2->DR;
		I2C2->CR1 &= ~I2C_CR1_ACK;
		cnt = i2c_wait_cnt;
		while (!(I2C2->SR1 & I2C_SR1_RXNE)){
			if (cnt-- == 0){
				return FAIL;
			}
		}
		this->grb[5] = I2C2->DR;
		I2C2->CR1 |= I2C_CR1_STOP;
		return OK;*/
	}
#else	
	//ILS29125
	I2CResult Color::raw_read_grb(){
		uint32_t cnt = i2c_wait_cnt;
		I2C2->CR1 |= I2C_CR1_PE;
		I2C2->CR1 |= I2C_CR1_START;
		while (!(I2C2->SR1 & I2C_SR1_SB)){
			if (cnt-- == 0){
				return FAIL;
			}
		}
		(void) I2C2->SR1;
		I2C2->DR = DEVICE_WRITE_ADDR;
		cnt = i2c_wait_cnt;
		while (!(I2C2->SR1 & I2C_SR1_ADDR)){
			if (cnt-- == 0){
				return FAIL;
			}
		}
		(void) I2C2->SR1;
		(void) I2C2->SR2;
		I2C2->DR = 0x09;	//green data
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
		I2C2->DR = DEVICE_READ_ADDR;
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
		this->grb[0] = I2C2->DR;
		I2C2->CR1 |= I2C_CR1_ACK;
		cnt = i2c_wait_cnt;
		while (!(I2C2->SR1 & I2C_SR1_RXNE)){
			if (cnt-- == 0){
				return FAIL;
			}
		}
		this->grb[1] = I2C2->DR;
		cnt = i2c_wait_cnt;
		while (!(I2C2->SR1 & I2C_SR1_RXNE)){
			if (cnt-- == 0){
				return FAIL;
			}
		}
		this->grb[2] = I2C2->DR;
		cnt = i2c_wait_cnt;
		while (!(I2C2->SR1 & I2C_SR1_RXNE)){
			if (cnt-- == 0){
				return FAIL;
			}
		}
		this->grb[3] = I2C2->DR;
		cnt = i2c_wait_cnt;
		while (!(I2C2->SR1 & I2C_SR1_RXNE)){
			if (cnt-- == 0){
				return FAIL;
			}
		}
		this->grb[4] = I2C2->DR;
		I2C2->CR1 &= ~I2C_CR1_ACK;
		cnt = i2c_wait_cnt;
		while (!(I2C2->SR1 & I2C_SR1_RXNE)){
			if (cnt-- == 0){
				return FAIL;
			}
		}
		this->grb[5] = I2C2->DR;
		I2C2->CR1 |= I2C_CR1_STOP;
		return OK;
	}
#endif

void Color::read_grb(){
	I2CResult result = this->raw_read_grb();
	if (result == FAIL){
		if (this->fail_cnt++ > fail_cnt_treshold){
			this->color_sensor_init();
			this->fail_cnt = 0;
		}
	}
	else{
		this->fail_cnt = 0;
		if ((this->grb[0] + this->grb[1] + this->grb[2] + this->grb[3] + this->grb[4] + this->grb[5]) == 0){
			this->null_fail_cnt++;
			if (this->null_fail_cnt++ > null_fail_cnt_treshold){
				this->color_sensor_init();
				this->null_fail_cnt = 0;
			}
		}
	}
	this->G = grb[0] | (grb[1] << 8);
	this->R = grb[2] | (grb[3] << 8);
	this->B = grb[4] | (grb[5] << 8);
}

I2CResult Color::color_sensor_init(){
	asd = 0;
	delayMicroseconds(10000);
	#ifdef BH1749
		if (this->read_byte(0x40, &asd) == OK){
			if ((asd & 0x0F) == 0x0D){
				if (this->write_byte(0x41, 0x2D) == OK){
					if (this->write_byte(0x42, 0x10) == OK){
						return OK;
					}
				}
			}
		}
	#else
		//ISL29125
		if (this->read_byte(0, &asd) == OK){
			if (asd == 0x7D){
				delayMicroseconds(10000);
				if (this->write_byte(1, 0x05) == OK){
					return OK;
				}
			}
		}
	#endif
	
	return FAIL;
}

void Color::initColor(void){
	this->fail_cnt = 0;
	this->null_fail_cnt = 0;
	redlib_i2c_init();
	this->color_sensor_init();
}

COLOR Color::get_color(void){
	return BLACK;
}