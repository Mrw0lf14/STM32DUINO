#ifndef Redlib_utils_h
#define Redlib_utils_h

	#define i2c_wait_cnt			10000
	typedef enum{
		RELEASED,
		PRESSED,
		CHANGED, 
		LATCHED
	} btn_state;
	
	typedef enum{
		//BLACK = 1,
		//WHITE = 2,
		CHANGED_VALUE = 3,
		NOT_CONNECTED
	} ir_state;
	
	typedef enum{
		TRANSPARENT,
		BLACK,
		WHITE,
		RED,
		ORANGE,
		YELLOW,
		GREEN,
		CYAN,
		BLUE,
		VIOLET,
		PREDEFINED_COLORS_COUNT,
		BROWN = 48192,
		GRAY = 33840,
		//GREEN = 2016,
		//YELLOW = 65504,
		//RED = 63488,
		//BLUE = 31,
		//WHITE = 65535
	} COLOR;
	
	typedef enum {
		FAIL,
		OK
	} I2CResult;

	void setupPin(GPIO_TypeDef * port, uint32_t pin, uint32_t mode);
	void redlib_i2c_init(void);
	
#endif