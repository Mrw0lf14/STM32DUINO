#include <Arduino.h>
#include <RGB.h>
#include <PWM_timer.h>

Channel::Channel(){
	this->my_channel = -1;
}

void Channel::write(uint16_t value){
	if (this->my_channel >= 0){
		pwm_timer.set_high_val(this->my_channel, value);
	}
}

int Channel::attach(int pin){
	this->my_channel = pwm_timer.attach_channel(pin);
	this->write(0);
	return this->my_channel;
}
