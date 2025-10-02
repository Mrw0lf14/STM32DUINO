#include <Arduino.h>
#include <Ultrasonic.h>

Ultrasonic::Ultrasonic(){
	this->my_echo_pin = -1;
	this->my_trig_pin = -1;
}

float Ultrasonic::readDistance(){
	int duration;
	float distance;
	if ((this->my_echo_pin >= 0) && (this->my_trig_pin >= 0)){
		digitalWrite(this->my_trig_pin, LOW); 
		delayMicroseconds(2);
		digitalWrite(this->my_trig_pin, HIGH);
		delayMicroseconds(10);
		digitalWrite(this->my_trig_pin, LOW);
		duration = pulseIn(this->my_echo_pin, HIGH);
		distance = duration * 0.017;
		return distance;
	}
	return std::numeric_limits<float>::infinity();
}

int Ultrasonic::attachTrig(int pin){
	this->my_trig_pin = pin;
	pinMode(this->my_trig_pin, OUTPUT);
	digitalWrite(this->my_trig_pin, LOW);
	return this->my_trig_pin;
}

int Ultrasonic::attachEcho(int pin){
	this->my_echo_pin = pin;
	pinMode(this->my_echo_pin, INPUT);
	return this->my_echo_pin;
}

