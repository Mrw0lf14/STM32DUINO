#include <Arduino.h>
#include "Display.h"

uint16_t rgb565(uint8_t R, uint8_t G, uint8_t B){	
	uint16_t result = (((uint16_t)R & 0xf8)<< 8) | (((uint16_t)G & 0xfc) << 3) | (B >> 3);
	if (result < PREDEFINED_COLORS_COUNT){
		result = PREDEFINED_COLORS_COUNT;
	}
	return result;
}

void Display::display_init(USART_TypeDef * USART){
	this->port = NULL;
	this->answer_pos = 0;
	this->debug_output = false;
	
	if (USART == USART3){
		this->port = &Serial3;
	}
	
	if (this->port){
		this->port->begin(115200);
	}
}

Display::Display(USART_TypeDef * USART){
	this->display_init(USART);
}

void Display::init(void){
	uint32_t cnt;
	
	if (this->port){
		#ifndef DISPLAY_HAS_STARTUP_CMD
			if (this->debug_output){
				Serial.println("set baud cmd");
			}
			sprintf(this->cmd, "baud=115200\xff\xff\xff");
			this->port->write(this->cmd, strlen(this->cmd));
			cnt = 100000;
			while(!this->port->available()){
				if (cnt-- == 0){
					break;
				}
			}
			this->check_error();
			
			if (this->debug_output){
				Serial.println("set output level cmd");
			}
			sprintf(this->cmd, "bkcmd=3\xff\xff\xff");
			this->port->write(this->cmd, strlen(this->cmd));
			cnt = 100000;
			while(!this->port->available()){
				if (cnt-- == 0){
					break;
				}
			}
			this->check_error();
		#endif
		
		this->select_page(1);
		this->set_brightness(100);
	}
}

void Display::select_page(int pagenum){
	if (this->debug_output){
		Serial.println("page cmd");
	}
	uint32_t cnt;
	if (this->port){
		sprintf(this->cmd, "page %d\xff\xff\xff", pagenum);
		this->port->write(this->cmd, strlen(this->cmd));
		cnt = 100000;
		while(!this->port->available()){
			if (cnt-- == 0){
				break;
			}
		}
		this->check_error();
	}
}

/*void Display::clear(void){
	if (this->debug_output){
		Serial.println("clear cmd");
	}
	uint32_t cnt;
	if (this->port){
		sprintf(this->cmd, "cls WHITE\xff\xff\xff");
		this->port->write(this->cmd, strlen(this->cmd));
		cnt = 100000;
		while(!this->port->available()){
			if (cnt-- == 0){
				break;
			}
		}
		this->check_error();
	}
}*/

void Display::fill(int x,int y, int w, int h, uint16_t color){
	color = check_color(color);
	if (this->debug_output){
		Serial.println("fill cmd");
	}
	uint32_t cnt;
	if (this->port){
		sprintf(this->cmd, "fill %d,%d,%d,%d,%d\xff\xff\xff", x, y, w, h, color);
		this->port->write(this->cmd, strlen(this->cmd));
		cnt = 100000;
		while(!this->port->available()){
			if (cnt-- == 0){
				break;
			}
		}
		this->check_error();
	}
}

void Display::draw_line(int x1, int y1, int x2, int y2, uint16_t color){
	color = check_color(color);
	if (this->debug_output){
		Serial.println("line cmd");
	}
	uint32_t cnt;
	if (this->port){
		sprintf(this->cmd, "line %d,%d,%d,%d,%d\xff\xff\xff", x1, y1, x2, y2, color);
		this->port->write(this->cmd, strlen(this->cmd));
		cnt = 100000;
		while(!this->port->available()){
			if (cnt-- == 0){
				break;
			}
		}
		this->check_error();
	}
}

void Display::draw_rect(int x1, int y1, int x2, int y2, uint16_t color){
	color = check_color(color);
	if (this->debug_output){
		Serial.println("rect cmd");
	}
	uint32_t cnt;
	if (this->port){
		sprintf(this->cmd, "draw %d,%d,%d,%d,%d\xff\xff\xff", x1, y1, x2, y2, color);
		this->port->write(this->cmd, strlen(this->cmd));
		cnt = 100000;
		while(!this->port->available()){
			if (cnt-- == 0){
				break;
			}
		}
		this->check_error();
	}
}

void Display::_draw_circle(int x, int y, int r, uint16_t color, bool fill){
	color = check_color(color);
	if (this->debug_output){
		Serial.println("circle cmd");
	}
	uint32_t cnt;
	if (this->port){
		if (fill){
			sprintf(this->cmd, "cirs %d,%d,%d,%d\xff\xff\xff", x, y, r, color);
		}
		else{
			sprintf(this->cmd, "cir %d,%d,%d,%d\xff\xff\xff", x, y, r, color);
		}
		this->port->write(this->cmd, strlen(this->cmd));
		cnt = 100000;
		while(!this->port->available()){
			if (cnt-- == 0){
				break;
			}
		}
		this->check_error();
	}
}

void Display::draw_text(int x, int y, int w, int h, int fontnum, uint16_t foreground, uint16_t background, int halign, int valign, int fillmode, const char * text){
	foreground = check_color(foreground);
	background = check_color(background);
	if (this->debug_output){
		Serial.println("text cmd");
	}
	uint32_t cnt;
	sprintf(this->cmd, "xstr %d,%d,%d,%d,%d,%d,%d,%d,%d,%d,\"%s\"\xff\xff\xff", x, y, w, h, fontnum, foreground, background, halign, valign, fillmode, text);
	this->port->write(this->cmd, strlen(this->cmd));
	cnt = 100000;
	while(!this->port->available()){
		if (cnt-- == 0){
			break;
		}
	}
	this->check_error();
}

uint16_t Display::check_color(uint16_t color){
	uint16_t result;
	if (color < PREDEFINED_COLORS_COUNT){
		switch(color){
			case 1:	//BLACK
				result = 1;
				break;
			case 2:	//WHITE
				result = 65535;
				break;
			case 3:	//RED
				result = 63488;
				break;
			case 4:	//ORANGE
				result = rgb565(253, 150, 11);
				break;
			case 5:	//YELLOW
				result = 65504;
				break;
			case 6:	//GREEN
				result = 2016;
				break;
			case 7:	//CYAN
				result = rgb565(188, 242, 253);
				break;
			case 8:	//BLUE
				result = 31;
				break;
			case 9:	//VIOLET
				result = rgb565(215, 0, 253);
				break;
			case 0:	//TRANSPARENT
			default:
				result = 0;
				break;
		}
		return result;
	}
	return color;
}

/*void Display::draw_text(int x, int y, int w, int h, int fontnum, uint16_t foreground, uint16_t background, int halign, int valign, int fillmode, display_text_var var){
	if (this->debug_output){
		Serial.println("text cmd");
	}
	uint32_t cnt;
	sprintf(this->cmd, "xstr %d,%d,%d,%d,%d,%d,%d,%d,%d,%d,t%d.txt\xff\xff\xff", x, y, w, h, fontnum, foreground, background, halign, valign, fillmode, var);
	this->port->write(this->cmd, strlen(this->cmd));
	cnt = 100000;
	while(!this->port->available()){
		if (cnt-- == 0){
			break;
		}
	}
	this->check_error();
}*/

/*void Display::set_var(display_text_var var, const char * text){
	if (this->debug_output){
		Serial.println("set text var cmd");
	}
	uint32_t cnt;
	sprintf(this->cmd, "t%d.txt=\"%s\"\xff\xff\xff", var, text);
	this->port->write(this->cmd, strlen(this->cmd));
	cnt = 100000;
	while(!this->port->available()){
		if (cnt-- == 0){
			break;
		}
	}
	this->check_error();
}



void Display::set_var(display_num_var var, int val){
	if (this->debug_output){
		Serial.println("set numeric var cmd");
	}
	uint32_t cnt;
	sprintf(this->cmd, "n%d.val=%d\xff\xff\xff", var, val);
	this->port->write(this->cmd, strlen(this->cmd));
	cnt = 100000;
	while(!this->port->available()){
		if (cnt-- == 0){
			break;
		}
	}
	this->check_error();
}*/

void Display::draw_pic(int x, int y, int pic_id){
	if (this->debug_output){
		Serial.println("pic cmd");
	}
	uint32_t cnt;
	sprintf(this->cmd, "pic %d,%d,%d\xff\xff\xff", x, y, pic_id);
	this->port->write(this->cmd, strlen(this->cmd));
	cnt = 100000;
	while(!this->port->available()){
		if (cnt-- == 0){
			break;
		}
	}
	this->check_error();
}

/*void Display::draw_cropped_pic(int destx, int desty, int x, int y, int w, int h, int pic_id){
	if (this->debug_output){
		Serial.println("xpic cmd");
	}
	uint32_t cnt;
	sprintf(this->cmd, "xpic %d,%d,%d,%d,%d,%d,%d\xff\xff\xff", destx, desty, w, h, x, y, pic_id);
	this->port->write(this->cmd, strlen(this->cmd));
	cnt = 100000;
	while(!this->port->available()){
		if (cnt-- == 0){
			break;
		}
	}
	this->check_error();
}*/

/*void Display::touch_enable(bool state){
	if (this->debug_output){
		Serial.println("touch enable cmd");
	}
	uint32_t cnt;
	if (this->port){
		if (state){
			sprintf(this->cmd, "thdra=1\xff\xff\xff");
		}
		else{
			sprintf(this->cmd, "thdra=0\xff\xff\xff");
		}
		this->port->write(this->cmd, strlen(this->cmd));
		cnt = 100000;
		while(!this->port->available()){
			if (cnt-- == 0){
				break;
			}
		}
		this->check_error();
	}
}*/

void Display::set_brightness(int level){
	if ((level >= 0) && (level <= 100)){
		if (this->debug_output){
			Serial.println("brightness cmd");
		}
		uint32_t cnt;
		if (this->port){
			sprintf(this->cmd, "dim=%d\xff\xff\xff", level);
			this->port->write(this->cmd, strlen(this->cmd));
			cnt = 100000;
			while(!this->port->available()){
				if (cnt-- == 0){
					break;
				}
			}
			this->check_error();
		}
	}
}

/*void Display::set_touch_brush_color(uint16_t color){
	if (this->debug_output){
		Serial.println("set touch brush cmd");
	}
	uint32_t cnt;
	if (this->port){
		sprintf(this->cmd, "thc=%d\xff\xff\xff", color);
		this->port->write(this->cmd, strlen(this->cmd));
		cnt = 100000;
		while(!this->port->available()){
			if (cnt-- == 0){
				break;
			}
		}
		this->check_error();
	}
}*/

void Display::set_debug_output(bool state){
	this->debug_output = state;
}

void Display::check_answer(){
	switch(this->answer[0]){
		case 0x00:	
			if (this->answer_pos == 6){  //Startup
				if (this->debug_output){
					Serial.println("Startup...");
				}
			}
			else{  //Invalid instruction
				if (this->debug_output){
					Serial.println("Invalid instruction");
				}
			}
			break;
		case 0x01:	//Successful execution of instruction
			if (this->debug_output){
				Serial.println("Success");
			}
			break;
		case 0x02:  //Component ID invalid
			if (this->debug_output){
				Serial.println("Component ID invalid");
			}
			break;
		case 0x03:  //Page ID invalid
			if (this->debug_output){
				Serial.println("Page ID invalid");
			}
			break;
		case 0x04:  //Picture ID invalid
			if (this->debug_output){
				Serial.println("Picture ID invalid");
			}
			break;
		case 0x05:  //Font ID invalid
			if (this->debug_output){
				Serial.println("Font ID invalid");
			}
			break;
		case 0x11:  //Baud rate setting invalid
			if (this->debug_output){
				Serial.println("Baud rate setting invalid");
			}
			break;
		case 0x12:  //Curve control ID number or channel number is invalid
			if (this->debug_output){
				Serial.println("Curve control ID number or channel number is invalid");
			}
			break;
		case 0x1a:  //Variable name invalid
			if (this->debug_output){
				Serial.println("Variable name invalid");
			}
			break;
		case 0x1b:  //Variable operation invalid
			if (this->debug_output){
				Serial.println("Variable operation invalid");
			}
			break;
		case 0x1c:  //Failed to assign
			if (this->debug_output){
				Serial.println("Failed to assign");
			}
			break;
		case 0x1d:  //Operate EEPROM failed
			if (this->debug_output){
				Serial.println("Operate EEPROM failed");
			}
			break;
		case 0x1e:  //Parameter quantity invalid
			if (this->debug_output){
				Serial.println("Parameter quantity invalid");
			}
			break;
		case 0x1f:  //IO operation failed
			if (this->debug_output){
				Serial.println("IO operation failed");
			}
			break;
		case 0x20:  //Undefined escape characters
			if (this->debug_output){
				Serial.println("Undefined escape characters");
			}
			break;
		case 0x23:  //Too long variable name
			if (this->debug_output){
				Serial.println("Too long variable name");
			}
			break;
		case 0x65:  //Touch event return data
			if (this->debug_output){
				Serial.println("Touch event return data");
			}
			break;
		case 0x66:  //Current page ID number returns
			if (this->debug_output){
				Serial.println("Current page ID number returns");
			}
			break;
		case 0x67:  //Touch coordinate data returns
			if (this->debug_output){
				Serial.println("Touch coordinate data returns");
			}
			break;
		case 0x68:  //Touch Event in sleep mode
			if (this->debug_output){
				Serial.println("Touch Event in sleep mode");
			}
			break;
		case 0x70:  //String variable data returns
			if (this->debug_output){
				Serial.println("String variable data returns");
			}
			break;
		case 0x71:  //Numeric variable data returns
			if (this->debug_output){
				Serial.println("Numeric variable data returns");
			}
			break;
		case 0x86:  //Device automatically enters into sleep mode
			if (this->debug_output){
				Serial.println("Device automatically enters into sleep mode");
			}
			break;
		case 0x87:  //Device automatically wake up
			if (this->debug_output){
				Serial.println("Device automatically wake up");
			}
			break;
		case 0x88:  //System successful start up
			if (this->debug_output){
				Serial.println("System successful start up");
			}
			break;
		case 0x89:  //Start SD card upgrade
			if (this->debug_output){
				Serial.println("Start SD card upgrade");
			}
			break;
		case 0xfd:  //Data transparent transmit finished
			if (this->debug_output){
				Serial.println("Data transparent transmit finished");
			}
			break;
		case 0xfe:  //Data transparent transmit ready
			if (this->debug_output){
				Serial.println("Data transparent transmit ready");
			}
			break;
		default:
			break;
	}
}

void Display::check_error(void){
	uint32_t cnt = 100000;
	if (this->port){
		while(1){
			if (this->port->available()){
				this->answer[answer_pos++] = this->port->read();
			}
			if (this->answer_pos > 2){
				if (this->answer[answer_pos-1] == 0xff){
					if (this->answer[answer_pos-2] == 0xff){
						if (this->answer[answer_pos-3] == 0xff){
							this->check_answer();
							break;
						}
					}
				}
			}
			if (cnt-- == 0){
				if (this->debug_output){
					Serial.println("Check error timeout");
				}
				break;
			}
		}
	}
	this->answer_pos = 0;
}

Display::Display(){
	this->display_init(USART3);
}

void Display::fill(uint16_t fillcolor){
	if (fillcolor){
		this->fill(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT, fillcolor);
	}
}

void Display::draw_rect(int x1, int y1, int x2, int y2, uint16_t color, uint16_t fillcolor){
	int startx, starty, endx, endy;
	startx = (x1 <= x2) ? x1: x2;
	endx = (startx == x1) ? x2: x1;
	starty = (y1 <= y2) ? y1: y2;
	endy = (starty == y1) ? y2: y1;
	if (fillcolor){
		this->fill(startx, starty, endx - startx, endy - starty, fillcolor);
	}
	if (color){
		this->draw_rect(startx, starty, endx, endy, color);
	}
}

void Display::draw_circle(int x, int y, int r, uint16_t color, uint16_t fillcolor){
	if (fillcolor){
		this->_draw_circle(x, y, r, fillcolor, true);
	}
	if (color){
		this->_draw_circle(x, y, r, color, false);
	}
}

void Display::draw_text(int x, int y, uint16_t color, uint16_t fillcolor, const char * text){
	if (color){
		if (fillcolor){
			this->draw_text(x, y, DISPLAY_WIDTH - x, 16, 0, color, fillcolor, 0, 0, 1, text);
		}
		else{
			this->draw_text(x, y, DISPLAY_WIDTH - x, 16, 0, color, fillcolor, 0, 0, 3, text);
		}
	}
}

void Display::draw_text(int x, int y, uint16_t color, uint16_t fillcolor, String text){
	this->draw_text(x, y, color, fillcolor, text.c_str());
}

void Display::draw_text(int x, int y, uint16_t color, uint16_t fillcolor, const char * text, uint16_t text_len){
	if (color){
		if (fillcolor){
			this->draw_text(x, y, text_len * ONE_SYMBOL_WIDTH, 16, 0, color, fillcolor, 0, 0, 1, text);
		}
		else{
			this->draw_text(x, y, text_len * ONE_SYMBOL_WIDTH, 16, 0, color, fillcolor, 0, 0, 3, text);
		}
	}
}

void Display::draw_text(int x, int y, uint16_t color, uint16_t fillcolor, String text, uint16_t text_len){
	this->draw_text(x, y, color, fillcolor, text.c_str(), text_len);
}