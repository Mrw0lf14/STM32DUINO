#ifndef Button_h
#define Button_h

	#include <inttypes.h>
	#include <functional>
	#include <redlib_utils.h>
	
	
	typedef std::function<void(void)> callback_function_t;
	
	class Button{
		public:
			Button();
			bool isPressed(void);
			int attach(int pin);
			void attach_interrupt(callback_function_t callback, btn_state state);
		private:
			int my_pin;
	};

#endif
