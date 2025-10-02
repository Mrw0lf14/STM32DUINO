#ifndef Accelerometer_h
#define Accelerometer_h

	#include <inttypes.h>
	#include <redlib_utils.h>
	
	#define ACC_X_OFFSET		0
	#define ACC_Y_OFFSET		2
	#define ACC_Z_OFFSET		4
	
	typedef enum{
		RANGE_2G,
		RANGE_4G,
		RANGE_8G,
		RANGE_16G
	} acc_range_t;

	class Accelerometer{
		private:
			acc_range_t range;
			volatile uint8_t fail_cnt;
			volatile int16_t acc_x, acc_y, acc_z;
			void read_acceleration(void);
			void sensor_init(void);
			I2CResult raw_read_acceleration(void);
			I2CResult raw_read_acceleration(uint8_t * output, uint8_t offset);
		public:
			void init(acc_range_t range);
			float get_x_acceleration(void);
			float get_y_acceleration(void);
			float get_z_acceleration(void);
			int16_t get_x_angle(void);
			int16_t get_y_angle(void);
			int16_t get_z_angle(void);
	};

#endif	//Accelerometer_h