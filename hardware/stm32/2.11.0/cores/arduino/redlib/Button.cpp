#include <Arduino.h>
#include <Button.h>


Button::Button(){
	this->my_pin = -1;
}

int Button::attach(int pin){
	this->my_pin = pin;
	pinMode(this->my_pin, INPUT);
	return this->my_pin;
}

bool Button::isPressed(){
	if (this->my_pin >= 0){
		return !((bool)digitalRead(this->my_pin));
	}
	return false;
}

void Button::attach_interrupt(callback_function_t callback, btn_state state){
	if (this->my_pin >= 0){
		if (state == RELEASED){
			attachInterrupt(this->my_pin, callback, RISING);
		}
		else if (state == PRESSED){
			attachInterrupt(this->my_pin, callback, FALLING);
		}
		else if (state == CHANGED){
			attachInterrupt(this->my_pin, callback, CHANGE);
		}
	}
}


