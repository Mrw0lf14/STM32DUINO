#ifndef Color_h
#define Color_h

	#include <inttypes.h>
	#include <redlib_utils.h>

	class Color{
		public:
			Color();
			uint16_t get_R(void);
			uint16_t get_G(void);
			uint16_t get_B(void);
			COLOR get_color(void);
		private:
			void initColor(void);
			I2CResult color_sensor_init(void);
			uint16_t R, G, B;
			uint8_t grb[6];
			uint8_t asd;
			uint8_t fail_cnt;
			uint8_t null_fail_cnt;
			void read_grb(void);
			I2CResult raw_read_grb(void);
			I2CResult write_byte(uint8_t reg_address, uint8_t data);
			I2CResult read_byte(uint8_t reg_address, uint8_t * data);
			void delay(void);
	};

#endif