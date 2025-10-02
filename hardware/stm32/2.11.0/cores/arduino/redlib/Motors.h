#ifndef Motors_h
#define Motors_h

	#include <inttypes.h>
	
	class M_ch{
		public:
			M_ch();
			int get_channel(void);
			void attach(int pin);
		private:
			int my_channel;
	};
	
	class Motors{
		public:
			Motors();
			void set_m1_value(uint16_t value);
			void set_m2_value(uint16_t value);
			void set_m3_value(uint16_t value);
			void set_m4_value(uint16_t value);
		private:
			M_ch m1_ch;
			M_ch m2_ch;
			M_ch m3_ch;
			M_ch m4_ch;
	};

	typedef enum{
		BACKWARD,
		FORWARD
	} motor_direction;

	void motorsInit(void);
	void M1(motor_direction dir, uint16_t velocity);
	void M2(motor_direction dir, uint16_t velocity);
	void M3(motor_direction dir, uint16_t velocity);
	void M4(motor_direction dir, uint16_t velocity);

#endif
