#include <Arduino.h>
#include <PWM_timer.h>
#include <HardwareTimer.h>

PWM_timer pwm_timer;
static HardwareTimer * timer;
PWM_pair channels_table[MAX_CHANNEL_CNT];
uint16_t tmp_low_table[MAX_CHANNEL_CNT];
uint16_t tmp_high_table[MAX_CHANNEL_CNT];

volatile uint16_t pwm_timer_tick;
int pwm_timer_channels_cnt;

static void timer_callback(){
	for (int i = 0; i < pwm_timer_channels_cnt; i++){ 		
		if (pwm_timer_tick == channels_table[i].get_low_val()){
			digitalWrite(channels_table[i].get_pin(), HIGH);
		}
		if (pwm_timer_tick == channels_table[i].get_high_val()){
			digitalWrite(channels_table[i].get_pin(), LOW);
		}
	} 
	
	pwm_timer_tick++;
	if (pwm_timer_tick == 1000){ 
		pwm_timer_tick = 0;
		for (int i = 0; i < pwm_timer_channels_cnt; i++){
			channels_table[i].set_low_val(tmp_low_table[i]);
			channels_table[i].set_high_val(tmp_high_table[i]);
		}
	}
}

void PWM_timer::timer_init(){
	timer = new HardwareTimer(TIM1);
	
	uint32_t prescaler = timer->getTimerClkFreq() / 1000000;
	
	timer->setPrescaleFactor(prescaler);
	timer->setCount(0);
	timer->setOverflow(20);
	timer->attachInterrupt(timer_callback);
	timer->setPreloadEnable(false);
	timer->resume();
}

PWM_pair::PWM_pair(){
	this->low_val = 0;
	this->high_val = 1;
	this->my_pin = -1;
}

PWM_pair::PWM_pair(int pin){
	this->low_val = 0;
	this->high_val = 1;
	this->my_pin = pin;
}

uint16_t PWM_pair::get_low_val(){
	return this->low_val;
}

uint16_t PWM_pair::get_high_val(){
	return this->high_val;
}

int PWM_pair::get_pin(void){
	return this->my_pin;
}

void PWM_pair::set_low_val(uint16_t value){
	this->low_val = value;
}

void PWM_pair::set_high_val(uint16_t value){
	this->high_val = value;
}

PWM_timer::PWM_timer(){
	this->timer_init();
	pwm_timer_tick = 0;
	pwm_timer_channels_cnt = 0;
}

int PWM_timer::attach_channel(int pin){
	if (pwm_timer_channels_cnt < MAX_CHANNEL_CNT){
		channels_table[pwm_timer_channels_cnt] = PWM_pair(pin);
		pinMode(pin, OUTPUT);
		pwm_timer_channels_cnt++;
		return (pwm_timer_channels_cnt - 1);
	}
	return -1;
}

void PWM_timer::set_low_val(int channel, uint16_t value){
	if (channel >= 0){
		if (value > 999){
			value = 999;
		}
		//channels_table[channel].set_low_val(value);
		tmp_low_table[channel] = value;
	}
}

void PWM_timer::set_high_val(int channel, uint16_t value){
	if (channel >= 0){
		if (value > 999){
			value = 999;
		}
		//channels_table[channel].set_high_val(value);
		tmp_high_table[channel] = value;
	}
}

void PWM_timer::get_table(){
	Serial.println("pwm table:");
	for (int i = 0; i < pwm_timer_channels_cnt; i++){
		Serial.print(i);
		Serial.print(":	low = ");
		Serial.print(channels_table[i].get_low_val());
		Serial.print(",	high = ");
		Serial.print(channels_table[i].get_high_val());
		Serial.print(",	pin = ");
		Serial.println(channels_table[i].get_pin());
	}
	Serial.println("");
}