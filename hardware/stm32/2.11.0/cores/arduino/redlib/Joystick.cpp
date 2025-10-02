#include <Arduino.h>
#include <redlib_utils.h>

#define up_button_value						290//343
#define center_button_value					440//514
#define down_button_value					600//681
#define left_button_value					777//840
#define right_button_value					1012//1014
#define buttons_treshold					50

void joystickInit(){

}

btn_state joystick_get_up_state(){
	uint32_t adc_data = analogRead(PC0);
	if ((adc_data >= up_button_value - buttons_treshold) && (adc_data <= up_button_value + buttons_treshold))
		return PRESSED;
	return RELEASED;
}

btn_state joystick_get_down_state(void){
	uint32_t adc_data = analogRead(PC0);
	if ((adc_data >= down_button_value - buttons_treshold) && (adc_data <= down_button_value + buttons_treshold))
		return PRESSED;
	return RELEASED;
}

btn_state joystick_get_left_state(void){
	uint32_t adc_data = analogRead(PC0);
	if ((adc_data >= left_button_value - buttons_treshold) && (adc_data <= left_button_value + buttons_treshold))
		return PRESSED;
	return RELEASED;
}

btn_state joystick_get_right_state(void){
	uint32_t adc_data = analogRead(PC0);
	if ((adc_data >= right_button_value - buttons_treshold) && (adc_data <= right_button_value + buttons_treshold))
		return PRESSED;
	return RELEASED;
}

btn_state joystick_get_center_state(void){
	uint32_t adc_data = analogRead(PC0);
	if ((adc_data >= center_button_value - buttons_treshold) && (adc_data <= center_button_value + buttons_treshold))
		return PRESSED;
	return RELEASED;
}