#include <Arduino.h>
#include <redlib_utils.h>


void setupPin(GPIO_TypeDef * port, uint32_t pin, uint32_t mode){
	RCC->APB2ENR |= (1 << (((uint32_t)port - APB2PERIPH_BASE) / 0x400));
	if (pin > 7){
		port->CRH &= ~(0xf  << ((pin - 8) * 4));
		port->CRH |= mode << ((pin - 8) * 4);
	}
	else{
		port->CRL &= ~(0xf << (pin * 4));
		port->CRL |= mode << (pin * 4);
	}
}

void redlib_i2c_init(){
	RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;
	setupPin(GPIOB, 11, 0xf);	//sda: PB11, atlernate mode od
	setupPin(GPIOB, 10, 0xf);	//scl: PB10, atlernate mode od
	AFIO->MAPR |= AFIO_MAPR_USART3_REMAP_PARTIALREMAP;
	
	RCC->APB1ENR |= RCC_APB1ENR_I2C2EN;
	I2C2->CR1 |= I2C_CR1_SWRST;
	uint32_t cnt = i2c_wait_cnt;
	while(cnt--);
	I2C2->CR1 &= ~I2C_CR1_SWRST;
	I2C2->CCR &= ~I2C_CCR_CCR;
	I2C2->CCR = 0x801E;						//400 kHz	
	I2C2->CR2 &= ~I2C_CR2_FREQ;
	I2C2->CR2 = 36;							//36 MHz apb1 freq
	I2C2->TRISE = 36;						//36 tacts for edge rise time in 1000 ns (1000ns * 36MHz)
	
}