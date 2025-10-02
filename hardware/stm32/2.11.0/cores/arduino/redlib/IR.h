#ifndef IR_h
#define IR_h

	#include <inttypes.h>
	#include <functional>
	#include <redlib_utils.h>

	typedef std::function<void(void)> callback_function_t;
	
	class IR{
		public:
			IR();
			ir_state readDigital(void);
			uint16_t readAnalog(void);
			int attachDigital(int pin);
			int attachAnalog(int pin);
			void attach_interrupt(callback_function_t callback, ir_state state);
		private:
			int my_analog_pin;
			int my_digital_pin;
	};

#endif
