#ifndef JOYSTICK_H
#define JOYSTICK_H

	#include <redlib_utils.h>
	
	void joystickInit(void);

	btn_state joystick_get_up_state(void);
	btn_state joystick_get_down_state(void);
	btn_state joystick_get_left_state(void);
	btn_state joystick_get_right_state(void);
	btn_state joystick_get_center_state(void);

#endif	//JOYSTICK_H