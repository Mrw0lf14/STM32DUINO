#include <Arduino.h>
#include <IR.h>

IR::IR(){
	this->my_analog_pin = -1;
	this->my_digital_pin = -1;
}

ir_state IR::readDigital(){
	if (this->my_digital_pin >= 0){
		return (ir_state)(digitalRead(this->my_digital_pin) + BLACK);
	}
	return NOT_CONNECTED;
}

uint16_t IR::readAnalog(){
	if (this->my_analog_pin >= 0){
		return analogRead(this->my_analog_pin);
	}
	return 0;
}

int IR::attachDigital(int pin){
	switch(pin){
		case D1:
		case D2:
		case D3:
		case D4:
		case D5:
		case D6:
		case D7:
		case D8:
		case D9:
		case D10:
		case A1:
		case A2:
		case A3:
		case A4:
		case A5:
		case A6:
		case A7:
		case A8:
		case A9:
		case A10:
			this->my_digital_pin = pin;
			pinMode(this->my_digital_pin, INPUT);
			return this->my_digital_pin;
			break;
		default:
			break;
	}
	return -1;
}

int IR::attachAnalog(int pin){
	switch(pin){
		case A1:
		case A2:
		case A3:
		case A4:
		case A5:
		case A6:
		case A7:
		case A8:
		case A9:
		case A10:
			this->my_analog_pin = pin;
			pinMode(this->my_analog_pin, INPUT);
			return this->my_analog_pin;
			break;
		default:
			break;
	}
	return -1;
}

void IR::attach_interrupt(callback_function_t callback, ir_state state){
	if (this->my_digital_pin >= 0){
		if (state == WHITE){
			attachInterrupt(this->my_digital_pin, callback, RISING);
		}
		else if (state == BLACK){
			attachInterrupt(this->my_digital_pin, callback, FALLING);
		}
		else if (state == CHANGED_VALUE){
			attachInterrupt(this->my_digital_pin, callback, CHANGE);
		}
	}
}
