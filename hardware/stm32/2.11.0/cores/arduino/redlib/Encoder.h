#ifndef ENCODER_H
#define ENCODER_H

	#include "Motors.h"
	#define MAX_ENCODER_CNT		28

	class Encoder{
		public:
			Encoder(int pin);
			~Encoder(void);
			void set_angle(int angle);
			void set_rotations(int rotations);
			int get_angle(void);
			int get_rotations(void);
			void set_motor(int motor_number);
			void set_direction(motor_direction dir);
			void set_velocity(uint16_t velocity);
			void interrupt_routine(void);
			bool is_running(void);
			void print_details(void);
			void set_angle_vel_dir(int angle, uint16_t velocity, motor_direction dir);
			void set_rot_vel_dir(int rotations, uint16_t velocity, motor_direction dir);
		private:
			int encoder_number;
			int encoder_pin;
			volatile bool prev_val;
			volatile bool motor_is_running;
			int setted_angle;
			volatile int current_angle;
			int motor_number;
			motor_direction dir;
			motor_direction current_dir;
			uint16_t setted_velocity;
			uint16_t current_velocity;
			void start_motor(motor_direction dir, uint16_t velocity);
			void stop_motor(void);
			
	};
	
	void encoder_common_isr(int number);
	void encodersInit(void);
	
#endif	//ENCODER_H
