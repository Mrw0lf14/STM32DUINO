#ifndef Ultrasonic_h
#define Ultrasonic_h

	#include <inttypes.h>
	#include <limits>
	
	class Ultrasonic{
		public:
			Ultrasonic();
			float readDistance();
			int attachTrig(int pin);
			int attachEcho(int pin);
		private:
			int my_echo_pin;
			int my_trig_pin;
	};

#endif
