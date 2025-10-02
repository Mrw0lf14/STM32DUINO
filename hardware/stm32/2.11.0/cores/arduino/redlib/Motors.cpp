#include <Arduino.h>
#include <Motors.h>
#include <PWM_timer.h>

#define M_EN				PB3
#define M1_DIR				PC1
#define M1_PWM				PA3
#define M2_DIR				PC2
#define M2_PWM				PA2
#define M3_DIR				PD2
#define M3_PWM				PB9
#define M4_DIR				PB5
#define M4_PWM				PA1

M_ch::M_ch(){
	this->my_channel = -1;
}
int M_ch::get_channel(){
	return this->my_channel;
}
void M_ch::attach(int pin){
	this->my_channel = pwm_timer.attach_channel(pin);
}

Motors::Motors(){
	this->m1_ch.attach(M1_PWM);
	this->m2_ch.attach(M2_PWM);
	this->m3_ch.attach(M3_PWM);
	this->m4_ch.attach(M4_PWM);
}
void Motors::set_m1_value(uint16_t value){
	pwm_timer.set_high_val(this->m1_ch.get_channel(), value);
}
void Motors::set_m2_value(uint16_t value){
	pwm_timer.set_high_val(this->m2_ch.get_channel(), value);
}
void Motors::set_m3_value(uint16_t value){
	pwm_timer.set_high_val(this->m3_ch.get_channel(), value);
}
void Motors::set_m4_value(uint16_t value){
	pwm_timer.set_high_val(this->m4_ch.get_channel(), value);
}

Motors * motors;

void motorsInit(){
	RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;
	
	pinMode(M1_DIR, OUTPUT);
	pinMode(M2_DIR, OUTPUT);
	pinMode(M3_DIR, OUTPUT);
	pinMode(M4_DIR, OUTPUT);
	digitalWrite(M1_DIR, LOW);
	digitalWrite(M2_DIR, LOW);
	digitalWrite(M3_DIR, LOW);
	digitalWrite(M4_DIR, LOW);
	
	motors = new Motors();

	AFIO->MAPR &= ~(AFIO_MAPR_SWJ_CFG);
	AFIO->MAPR |= AFIO_MAPR_SWJ_CFG_1;
	pinMode(M_EN, OUTPUT);
	digitalWrite(M_EN, HIGH);
}

void M1(motor_direction dir, uint16_t velocity){
	if (velocity > 1000){
		velocity = 1000;
	}
	motors->set_m1_value(velocity);
	if (dir == FORWARD){
		digitalWrite(M1_DIR, LOW);
	}
	else if (dir == BACKWARD){
		digitalWrite(M1_DIR, HIGH);
	}
}

void M2(motor_direction dir, uint16_t velocity){
	if (velocity > 1000){
		velocity = 1000;
	}
	motors->set_m2_value(velocity);
	if (dir == FORWARD){
		digitalWrite(M2_DIR, LOW);
	}
	else if (dir == BACKWARD){
		digitalWrite(M2_DIR, HIGH);
	}
}

void M3(motor_direction dir, uint16_t velocity){
	if (velocity > 1000){
		velocity = 1000;
	}
	motors->set_m3_value(velocity);
	if (dir == FORWARD){
		digitalWrite(M3_DIR, LOW);
	}
	else if (dir == BACKWARD){
		digitalWrite(M3_DIR, HIGH);
	}
}

void M4(motor_direction dir, uint16_t velocity){
	if (velocity > 1000){
		velocity = 1000;
	}
	motors->set_m4_value(velocity);
	if (dir == FORWARD){
		digitalWrite(M4_DIR, LOW);
	}
	else if (dir == BACKWARD){
		digitalWrite(M4_DIR, HIGH);
	}
}
