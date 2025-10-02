#ifndef PWM_timer_h
#define PWM_timer_h

#define MAX_CHANNEL_CNT			20

class PWM_pair{
	public:
		void set_low_val(uint16_t value);
		void set_high_val(uint16_t value);
		uint16_t get_low_val(void);
		uint16_t get_high_val(void);
		PWM_pair();
		PWM_pair(int pin);
		int get_pin(void);
	private:
		uint16_t low_val;
		uint16_t high_val;
		int my_pin;
};

class PWM_timer{
	public:
		PWM_timer();
		int attach_channel(int pin);
		void set_low_val(int pin, uint16_t value);
		void set_high_val(int pin, uint16_t value);
		void get_table(void);
	private:
		void timer_init(void);
};

extern PWM_timer pwm_timer;

#endif
