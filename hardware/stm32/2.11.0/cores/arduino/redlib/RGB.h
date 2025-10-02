#ifndef RGB_h
#define RGB_h

	#include <inttypes.h>

	class Channel{
		public:
			Channel();
			void write(uint16_t value);
			int attach(int pin);
		private:
			int my_channel;
	};
	
	class RGB{
		public:
			Channel R;
			Channel G;
			Channel B;
	};

#endif
