#include <Arduino.h>
#include "Encoder.h"

static void (* enc_isr[MAX_ENCODER_CNT])(void);
static Encoder * encoder_table[MAX_ENCODER_CNT];
static int encoder_table_number = 0;
static bool init_isr_table = false;

volatile uint32_t isr_cnt = 0;

void Encoder::interrupt_routine(){
	bool val = digitalRead(this->encoder_pin);
	if (val && !(this->prev_val)){
		if (this->motor_is_running)
		{
			if (this->current_angle < this->setted_angle){
				this->current_angle += 30;
			}
			else if (this->current_angle > this->setted_angle){
				this->current_angle -= 30;
			}
			
			if (this->current_angle == this->setted_angle){
				this->stop_motor();
			}
		}
		else{
			//inertia
			//Serial.printf("Encoder %d moved by inertia\r\n", this->encoder_number);
		}
	}
	this->prev_val = val;
}

bool Encoder::is_running(void){
	return this->motor_is_running;
}

Encoder::Encoder(int pin){
	encodersInit();
	if (encoder_table_number < MAX_ENCODER_CNT){
		this->encoder_number = encoder_table_number;
		encoder_table[encoder_table_number] = this;
		
		this->encoder_pin = pin;
		if (pin >= 0){
			attachInterrupt(pin, enc_isr[encoder_table_number], CHANGE);
		}
		
		this->motor_is_running = false;
		this->current_angle = 0;
		this->setted_angle = 0;
		this->prev_val = false;
		this->motor_number = 0;
		this->dir = BACKWARD;
		this->current_dir = this->dir;
		this->setted_velocity = 0;
		this->current_velocity = 0;

		encoder_table_number++;
	}
}

Encoder::~Encoder(){
	encoder_table_number--;
}

void Encoder::set_angle(int angle){
	this->setted_angle = angle / 30;
	this->setted_angle *= 30;
	if (this->current_angle < angle){
		this->current_dir = this->dir;
		this->current_velocity = this->setted_velocity;
		this->start_motor(this->current_dir, this->current_velocity);
	}
	else if (this->current_angle > angle){
		this->current_dir = this->dir == FORWARD ? BACKWARD : FORWARD;
		this->current_velocity = this->setted_velocity;
		this->start_motor(this->current_dir, this->current_velocity);
	}
}

void Encoder::set_angle_vel_dir(int angle, uint16_t velocity, motor_direction dir){
	this->set_direction(dir);
	this->set_velocity(velocity);
	this->set_angle(angle);
}

void Encoder::set_rot_vel_dir(int rotations, uint16_t velocity, motor_direction dir){
	this->set_direction(dir);
	this->set_velocity(velocity);
	this->set_rotations(rotations);
}

void Encoder::set_rotations(int rotations){
	this->set_angle(rotations * 360);
}

int Encoder::get_angle(void){
	return this->current_angle;
}

int Encoder::get_rotations(void){
	return this->current_angle / 360;
}

void Encoder::set_motor(int motor_number){
	this->motor_number = motor_number;
}

void Encoder::set_direction(motor_direction dir){
	this->dir = dir;
}

void Encoder::set_velocity(uint16_t velocity){
	this->setted_velocity = velocity;
}

void Encoder::start_motor(motor_direction dir, uint16_t velocity){
	this->motor_is_running = true;
	switch(this->motor_number){
		case 1:
			M1(dir, velocity);
			break;
		case 2:
			M2(dir, velocity);
			break;
		case 3:
			M3(dir, velocity);
			break;
		case 4:
			M4(dir, velocity);
			break;
		default:
			break;
	}
}

void Encoder::stop_motor(){
	this->motor_is_running = false;
	switch(this->motor_number){
		case 1:
			M1(BACKWARD, 0);
			break;
		case 2:
			M2(BACKWARD, 0);
			break;
		case 3:
			M3(BACKWARD, 0);
			break;
		case 4:
			M4(BACKWARD, 0);
			break;
		default:
			break;
	}
}

void Encoder::print_details(){
	Serial.printf("Encoder %d: pin %d, setted_angle %d, current_angle %d, current_rotations %d\r\n",
	this->encoder_number, this->encoder_pin, this->setted_angle, this->get_angle(), this->get_rotations());
}

void encoder_common_isr(int number){
	Encoder * enc = encoder_table[number];
	enc->interrupt_routine();
}

void encoder_isr_0(){
	encoder_common_isr(0);
}

void encoder_isr_1(){
	encoder_common_isr(1);
}

void encoder_isr_2(){
	encoder_common_isr(2);
}

void encoder_isr_3(){
	encoder_common_isr(3);
}

void encoder_isr_4(){
	encoder_common_isr(4);
}

void encoder_isr_5(){
	encoder_common_isr(5);
}

void encoder_isr_6(){
	encoder_common_isr(6);
}

void encoder_isr_7(){
	encoder_common_isr(7);
}

void encoder_isr_8(){
	encoder_common_isr(8);
}

void encoder_isr_9(){
	encoder_common_isr(9);
}

void encoder_isr_10(){
	encoder_common_isr(10);
}

void encoder_isr_11(){
	encoder_common_isr(11);
}

void encoder_isr_12(){
	encoder_common_isr(12);
}

void encoder_isr_13(){
	encoder_common_isr(13);
}

void encoder_isr_14(){
	encoder_common_isr(14);
}

void encoder_isr_15(){
	encoder_common_isr(15);
}

void encoder_isr_16(){
	encoder_common_isr(16);
}

void encoder_isr_17(){
	encoder_common_isr(17);
}

void encoder_isr_18(){
	encoder_common_isr(18);
}

void encoder_isr_19(){
	encoder_common_isr(19);
}

void encoder_isr_20(){
	encoder_common_isr(20);
}

void encoder_isr_21(){
	encoder_common_isr(21);
}

void encoder_isr_22(){
	encoder_common_isr(22);
}

void encoder_isr_23(){
	encoder_common_isr(23);
}

void encoder_isr_24(){
	encoder_common_isr(24);
}

void encoder_isr_25(){
	encoder_common_isr(25);
}

void encoder_isr_26(){
	encoder_common_isr(26);
}

void encoder_isr_27(){
	encoder_common_isr(27);
}

void encodersInit(){
	if (init_isr_table == false){
		enc_isr[0] = encoder_isr_0;
		enc_isr[1] = encoder_isr_1;
		enc_isr[2] = encoder_isr_2;
		enc_isr[3] = encoder_isr_3;
		enc_isr[4] = encoder_isr_4;
		enc_isr[5] = encoder_isr_5;
		enc_isr[6] = encoder_isr_6;
		enc_isr[7] = encoder_isr_7;
		enc_isr[8] = encoder_isr_8;
		enc_isr[9] = encoder_isr_9;
		enc_isr[10] = encoder_isr_10;
		enc_isr[11] = encoder_isr_11;
		enc_isr[12] = encoder_isr_12;
		enc_isr[13] = encoder_isr_13;
		enc_isr[14] = encoder_isr_14;
		enc_isr[15] = encoder_isr_15;
		enc_isr[16] = encoder_isr_16;
		enc_isr[17] = encoder_isr_17;
		enc_isr[18] = encoder_isr_18;
		enc_isr[19] = encoder_isr_19;
		enc_isr[20] = encoder_isr_20;
		enc_isr[21] = encoder_isr_21;
		enc_isr[22] = encoder_isr_22;
		enc_isr[23] = encoder_isr_23;
		enc_isr[24] = encoder_isr_24;
		enc_isr[25] = encoder_isr_25;
		enc_isr[26] = encoder_isr_26;
		enc_isr[27] = encoder_isr_27;
		init_isr_table = true;
	}
}